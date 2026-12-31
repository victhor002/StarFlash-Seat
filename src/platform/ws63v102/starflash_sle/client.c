#include "link.h"
#include "app_init.h"
#include "sle_ssap_client.h"

/* sdkv102 1.10.102, libbth_gle.a only. On re-enable gle_cleanup has
 * released the transport callbacks but btsrv_sle_ssapc_init skips their
 * registration (107). The exported no-argument helper installs the SDK's
 * own handlers. A library change requires rechecking this private ABI. */
extern void ssapc_register_interbal_cbks(void);

static enum {
    BOOT, DISABLING, BACKOFF, SCAN_START, SCANNING, SELECTING, STOPPING, CONNECTING, PAIRING,
    EXCHANGE, SERVICES, PROPERTIES, SUBSCRIBE, WRITING, READING, INTERVAL, HALTED
} state;
static uint8_t client_id;
static unsigned failures;
static bool ambiguous, planned, restarted;
static uint8_t seq = 1;
static uint32_t sent, matched, start_ms;
static struct client_session {
    uint16_t first, last, handle;
    bool read, notified;
    sf_frame tx;
} session;

static void disabled(errcode_t rc)
{
    sf_post((sf_event){ .kind = DISABLED, .status = rc });
}

static void scan_on(errcode_t rc)
{
    sf_post((sf_event){ .kind = RADIO_ON, .status = rc });
}

static void scan_off(errcode_t rc)
{
    sf_post((sf_event){ .kind = RADIO_OFF, .status = rc });
}

static void scan_result(sle_seek_result_info_t *result)
{
    if (result && sf_target(result->data, result->data_length)) {
        sf_post((sf_event){ .kind = MATCH, .addr = result->addr });
    }
}

static void service_cb(uint8_t id, uint16_t conn, ssapc_find_service_result_t *p, errcode_t rc)
{
    if (p) {
        sf_post((sf_event){ .kind = SERVICE, .id = id, .conn = conn, .status = rc,
                            .handle = p->start_hdl, .end = p->end_hdl, .uuid = p->uuid });
    }
}

static void property_cb(uint8_t id, uint16_t conn, ssapc_find_property_result_t *p, errcode_t rc)
{
    if (p) {
        sf_event e = { .kind = PROPERTY, .id = id, .conn = conn, .status = rc,
                       .handle = p->handle, .ops = p->operate_indication, .uuid = p->uuid };
        for (unsigned i = 0; i < p->descriptors_count; ++i) {
            if (p->descriptors_type[i] == SF_CCC) {
                e.ccc = true;
            }
        }
        sf_post(e);
    }
}

static void found_cb(uint8_t id, uint16_t conn, ssapc_find_structure_result_t *p, errcode_t rc)
{
    sf_post((sf_event){ .kind = FOUND, .id = id, .conn = conn, .status = rc,
                        .type = p ? p->type : UINT8_MAX });
}

static void write_cb(uint8_t id, uint16_t conn, ssapc_write_result_t *p, errcode_t rc)
{
    sf_post((sf_event){ .kind = WRITE, .id = id, .conn = conn, .status = rc,
                        .handle = p ? p->handle : 0, .type = p ? p->type : 0 });
}

static void received(sf_kind kind, uint8_t id, uint16_t conn, ssapc_handle_value_t *p, errcode_t rc)
{
    sf_event e = { .kind = kind, .id = id, .conn = conn, .status = rc };
    if (p) {
        e.handle = p->handle;
        sf_copy(&e.frame, p->data, p->data_len);
    }
    sf_post(e);
}

static void read_cb(uint8_t id, uint16_t conn, ssapc_handle_value_t *p, errcode_t rc)
{
    received(READ, id, conn, p, rc);
}

static void notify_cb(uint8_t id, uint16_t conn, ssapc_handle_value_t *p, errcode_t rc)
{
    received(NOTIFY, id, conn, p, rc);
}

bool role_register(void)
{
    static ssapc_callbacks_t callbacks = {
        .exchange_info_cb = sf_mtu, .find_structure_cb = service_cb,
        .ssapc_find_property_cbk = property_cb, .find_structure_cmp_cb = found_cb,
        .write_cfm_cb = write_cb, .read_cfm_cb = read_cb, .notification_cb = notify_cb
    };
    return sf_ok("ssapc_callbacks", ssapc_register_callbacks(&callbacks));
}

void role_reset(void)
{
    session = (struct client_session){0};
    ambiguous = false;
    /* 102: reconnect alone can repeatedly return PAIRING_REJECT after peer RST.
     * Restart the local stack once per outage, only after disconnect completion. */
    if (link_state.pair_rejected && !restarted) {
        restarted = true;
        state = DISABLING;
        sf_wait("disable", SF_TIMEOUT);
        if (!sf_ok("unregister", ssapc_unregister_client(client_id)) || !sf_ok("disable", disable_sle())) {
            state = HALTED;
            sf_wait(NULL, 0);
        }
        return;
    }
    state = BACKOFF;
    sf_wait("rescan", 1000);
}

static void scan(void)
{
    static sle_seek_param_t params = {
        .seek_phys = SLE_SEEK_PHY_1M, .seek_type = {SLE_SEEK_PASSIVE},
        .seek_interval = {100}, .seek_window = {100}
    };
    if (++failures > 10) {
        state = HALTED;
        LOG("retry limit, RST required");
        return;
    }
    state = SCAN_START;
    sf_wait("scan_start", SF_TIMEOUT);
    if (!sf_ok("seek_param", sle_set_seek_param(&params)) || !sf_ok("seek", sle_start_seek())) {
        role_reset();
    }
}

bool role_accept(const sf_event *e)
{
    return state == CONNECTING && sf_same(&link_state.addr, &e->addr);
}

static void scan_event(const sf_event *e)
{
    if (e->kind == RADIO_ON && state == SCAN_START) {
        if (sf_ok("scan_cb", e->status)) {
            state = SCANNING;
            sf_wait("scanning", 15000);
        } else {
            role_reset();
        }
    } else if (e->kind == MATCH && state == SCANNING) {
        link_state.addr = e->addr;
        state = SELECTING;
        LOG("match " SF_NAME " type=%u", e->addr.type);
        sf_wait("select", 600);
    } else if (e->kind == MATCH && (state == SELECTING || state == STOPPING)) {
        if (!sf_same(&link_state.addr, &e->addr)) {
            ambiguous = true;
        }
    } else if (e->kind == RADIO_OFF && state >= SCAN_START && state <= STOPPING) {
        if (!sf_ok("stop_cb", e->status) || state != STOPPING || ambiguous) {
            role_reset();
            return;
        }
        state = CONNECTING;
        sf_wait("connect", 15000);
        if (!sf_ok("connect", sle_connect_remote_device(&link_state.addr))) {
            role_reset();
        }
    } else if (e->kind == DISCONNECTED && state == CONNECTING) {
        role_reset();
    }
}

static void exchange_mtu(void)
{
    uint8_t pair = 0;
    errcode_t rc = sle_get_pair_state(&link_state.addr, &pair);
    LOG("pair_state=%u rc=%x", pair, rc);
    state = EXCHANGE;
    sf_wait("mtu", SF_TIMEOUT);
    if (!sf_ok("exchange", ssapc_exchange_info_req(client_id, link_state.conn, &exchange))) {
        sf_disconnect("exchange");
    }
}

static void find(uint8_t type, uint16_t first, uint16_t last)
{
    static ssapc_find_structure_param_t query;
    query = (ssapc_find_structure_param_t){ .type = type, .start_hdl = first, .end_hdl = last };
    state = type == SSAP_FIND_TYPE_PROPERTY ? PROPERTIES : SERVICES;
    sf_wait("find", SF_TIMEOUT);
    LOG("find type=%u range=%u-%u", type, first, last);
    if (!sf_ok("find", ssapc_find_structure(client_id, link_state.conn, &query))) {
        sf_disconnect("find");
    }
}

static void write_value(bool subscribe)
{
    static uint8_t ccc[] = {1, 0};
    static ssapc_write_param_t req;
    if (subscribe) {
        state = SUBSCRIBE;
        req = (ssapc_write_param_t){ .handle = session.handle, .type = SF_CCC, .data_len = 2, .data = ccc };
    } else {
        state = WRITING;
        session.read = session.notified = false;
        sf_encode(&session.tx, SF_WRITE, seq);
        req = (ssapc_write_param_t){ .handle = session.handle, .type = SF_VALUE,
                                      .data_len = session.tx.len, .data = session.tx.bytes };
        sf_dump("write_tx", &session.tx);
        ++sent;
    }
    start_ms = sf_now();
    sf_wait("write_cfm", SF_TIMEOUT);
    if (!sf_ok(subscribe ? "ccc=0001" : "write", ssapc_write_req(client_id, link_state.conn, &req))) {
        sf_disconnect("write");
    }
}

static void discovery_event(const sf_event *e)
{
    uint16_t uuid = sf_uuid16(&e->uuid);
    if (e->kind == SERVICE && state == SERVICES) {
        LOG("service uuid=%x len=%u range=%u-%u", uuid, e->uuid.len, e->handle, e->end);
        if (uuid == SF_SERVICE) {
            if (session.first || !e->handle || e->end < e->handle) {
                sf_disconnect("invalid_service");
                return;
            }
            session.first = e->handle;
            session.last = e->end;
        }
    } else if (e->kind == PROPERTY && state == PROPERTIES) {
        LOG("property uuid=%x len=%u h=%u ops=%x ccc=%u", uuid, e->uuid.len, e->handle, e->ops, e->ccc);
        if (uuid == SF_PROPERTY) {
            if (session.handle || e->handle < session.first || e->handle > session.last ||
                (e->ops & SF_OPS) != SF_OPS || !e->ccc) {
                sf_disconnect("invalid_property");
                return;
            }
            session.handle = e->handle;
        }
    } else if (e->kind == FOUND && state == SERVICES && e->type == SSAP_FIND_TYPE_PRIMARY_SERVICE) {
        if (session.first) {
            find(SSAP_FIND_TYPE_PROPERTY, session.first, session.last);
        } else {
            sf_disconnect("missing_service");
        }
    } else if (e->kind == FOUND && state == PROPERTIES && e->type == SSAP_FIND_TYPE_PROPERTY) {
        if (session.handle) {
            write_value(true);
        } else {
            sf_disconnect("missing_property");
        }
    }
}

static void traffic(const sf_event *e)
{
    /* 097: the stack reports handle 0 on read responses only. Correlate the
     * sole outstanding read by connection, phase and exact echo below. */
    bool implicit_read = e->kind == READ && !e->handle && state == READING && !session.read;
    if (!session.handle || (e->handle != session.handle && !implicit_read)) {
        LOG("ignored h=%u", e->handle);
        return;
    }
    if (e->kind == WRITE) {
        LOG("write_cfm h=%u type=%u dt=%u", e->handle, e->type, e->at - start_ms);
        if (state == SUBSCRIBE && e->type == SF_CCC) {
            write_value(false);
        } else if (state == WRITING && e->type == SF_VALUE) {
            state = READING;
            sf_wait("read_notify", SF_TIMEOUT);
            if (!sf_ok("read", ssapc_read_req(client_id, link_state.conn, session.handle, SF_VALUE))) {
                sf_disconnect("read");
            }
        }
        return;
    }
    if (implicit_read) {
        LOG("read_cfm h=0 pending=%u", session.handle);
    }
    bool read = e->kind == READ;
    sf_dump(read ? "read_rx" : "notify_rx", &e->frame);
    if (state != READING || (read ? session.read : session.notified)) {
        LOG("duplicate_or_late kind=%u", e->kind);
        return;
    }
    if (!sf_matches(&e->frame, read ? SF_WRITE : SF_NOTIFY, seq)) {
        LOG("mismatch expected=%u got=%u", seq, e->frame.bytes[4]);
        sf_disconnect("content");
        return;
    }
    if (read) {
        session.read = true;
    } else {
        session.notified = true;
    }
    if (session.read && session.notified) {
        LOG("complete gen=%u seq=%u sent=%u matched=%u dt=%u", link_state.generation,
            seq, sent, ++matched, e->at - start_ms);
        ++seq;
        failures = 0;
        restarted = false;
        if (!planned) {
            planned = true;
            sf_disconnect("planned");
        } else {
            state = INTERVAL;
            sf_wait("next", 1000);
        }
    }
}

void role_event(const sf_event *e)
{
    static sle_uuid_t app;
    if (e->kind == DISABLED && state == DISABLING) {
        state = BOOT;
        sf_wait("enable", SF_TIMEOUT);
        if (!sf_ok("disable_cb", e->status) || !sf_ok("enable_sle", enable_sle())) {
            state = HALTED;
            sf_wait(NULL, 0);
        }
    } else if (e->kind == ENABLED && state == BOOT) {
        app = sf_uuid(0x5302);
        if (!sf_ok("enabled", e->status)) {
            state = HALTED;
            sf_wait(NULL, 0);
            return;
        }
        if (restarted) {
            ssapc_register_interbal_cbks();
            LOG("ssapc transport callbacks requested");
        }
        if (!sf_ok("register_client", ssapc_register_client(&app, &client_id))) {
            state = HALTED;
            sf_wait(NULL, 0);
            return;
        }
        LOG("client=%u", client_id);
        scan();
    } else if (e->kind == CONNECTED) {
        if (e->pair == SLE_PAIR_PAIRED) {
            exchange_mtu();
        } else {
            state = PAIRING;
            sf_wait("pair", 15000);
            if (e->pair == SLE_PAIR_NONE && !sf_ok("pair", sle_pair_remote_device(&link_state.addr))) {
                sf_disconnect("pair");
            }
        }
    } else if (!link_state.up) {
        scan_event(e);
    } else if (e->kind == PAIRED && state == PAIRING) {
        exchange_mtu();
    } else if (e->kind >= MTU) {
        /* sdkv102 dispatches client callbacks with ID zero even for a registered client. */
        LOG("cb=%u id=%u conn=%u type=%u rc=%x at=%u", e->kind, e->id, e->conn, e->type, e->status, e->at);
        if (e->id && e->id != client_id) {
            return;
        }
        if (e->status) {
            sf_disconnect("ssap");
        } else if (e->kind == MTU && state == EXCHANGE && e->ops >= SF_FRAME_MAX) {
            find(SSAP_FIND_TYPE_PRIMARY_SERVICE, 1, UINT16_MAX);
        } else if (e->kind >= WRITE) {
            traffic(e);
        } else {
            discovery_event(e);
        }
    }
}

void role_timeout(void)
{
    switch (state) {
        case BACKOFF:
            scan();
            break;
        case SCANNING:
            sf_wait("scanning", 15000);
            break;
        case SELECTING:
        case SCAN_START:
            ambiguous = ambiguous || state == SCAN_START;
            state = STOPPING;
            sf_wait("stop", SF_TIMEOUT);
            if (!sf_ok("stop_seek", sle_stop_seek())) {
                role_reset();
            }
            break;
        case STOPPING:
            role_reset();
            break;
        case INTERVAL:
            write_value(false);
            break;
        case DISABLING:
        case BOOT:
            state = HALTED;
            LOG("stack timeout, RST required");
            break;
        default:
            sf_disconnect("timeout");
            break;
    }
}

static void hh_client_entry(void)
{
    static sle_announce_seek_callbacks_t radio = {
        .sle_disable_cb = disabled,
        .seek_enable_cb = scan_on, .seek_disable_cb = scan_off, .seek_result_cb = scan_result
    };
    sf_start("SF-D5-HH-CLIENT-04", &radio);
}

app_run(hh_client_entry);
