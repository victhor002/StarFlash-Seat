#include "link.h"
#include "app_init.h"
#include "sle_ssap_server.h"
#ifdef SF_FSR_SLE
#include "bearpi_fsr.h"
#endif

#define ADV 1U
static enum { BOOT, STARTING, ADVERTISING, LISTEN, ONLINE, BACKOFF, HALTED } state;
static uint8_t server_id;
static uint16_t service, property;
static unsigned failures;
static bool subscribed, pending, have_seq;
static sf_frame echo, report;
static uint8_t config[2];
static uint32_t writes, reads, notifications;

static void started(uint8_t id, uint16_t handle, errcode_t rc)
{
    sf_post((sf_event){ .kind = STARTED, .id = id, .handle = handle, .status = rc });
}

static void advertised(uint32_t id, errcode_t rc)
{
    if (id == ADV) {
        sf_post((sf_event){ .kind = RADIO_ON, .status = rc });
    }
}

static void stopped(uint32_t id, errcode_t rc)
{
    if (id == ADV) {
        sf_post((sf_event){ .kind = RADIO_OFF, .status = rc });
    }
}

static void terminal(uint32_t id)
{
    stopped(id, 0);
}

static void write_request(uint8_t id, uint16_t conn, ssaps_req_write_cb_t *req, errcode_t rc)
{
    if (req) {
        sf_event event = { .kind = WRITE, .id = id, .conn = conn, .status = rc,
                           .handle = req->handle, .type = req->type, .request = req->request_id,
                           .respond = req->need_rsp, .authorize = req->need_authorize };
        sf_copy(&event.frame, req->value, req->length);
        sf_post(event);
    }
}

static void read_request(uint8_t id, uint16_t conn, ssaps_req_read_cb_t *req, errcode_t rc)
{
    if (req) {
        sf_post((sf_event){ .kind = READ, .id = id, .conn = conn, .status = rc,
                            .handle = req->handle, .type = req->type, .request = req->request_id,
                            .respond = req->need_rsp, .authorize = req->need_authorize });
    }
}

bool role_register(void)
{
    static ssaps_callbacks_t callbacks = {
        .start_service_cb = started, .mtu_changed_cb = sf_mtu,
        .write_request_cb = write_request, .read_request_cb = read_request
    };
    return sf_ok("ssaps_callbacks", ssaps_register_callbacks(&callbacks));
}

static bool start_service(void)
{
    static sle_uuid_t app, uuid;
    static uint8_t initial[SF_FRAME_MAX];
    static ssaps_property_info_t value = {
        .permissions = SSAP_PERMISSION_READ | SSAP_PERMISSION_WRITE,
        .operate_indication = SF_OPS,
        .value_len = sizeof(initial), .value = initial
    };
    static ssaps_desc_info_t desc = {
        .permissions = SSAP_PERMISSION_READ | SSAP_PERMISSION_WRITE,
        .operate_indication = SSAP_OPERATE_INDICATION_BIT_READ | SSAP_OPERATE_INDICATION_BIT_WRITE,
        .type = SF_CCC, .value_len = sizeof(config), .value = config
    };
    app = sf_uuid(0x5301);
    uuid = sf_uuid(SF_SERVICE);
    value.uuid = sf_uuid(SF_PROPERTY);
    if (!sf_ok("register_server", ssaps_register_server(&app, &server_id)) ||
        !sf_ok("set_info", ssaps_set_info(server_id, &exchange)) ||
        !sf_ok("add_service", ssaps_add_service_sync(server_id, &uuid, true, &service)) ||
        !sf_ok("add_property", ssaps_add_property_sync(server_id, service, &value, &property)) ||
        !sf_ok("add_ccc", ssaps_add_descriptor_sync(server_id, service, property, &desc))) {
        return false;
    }
    LOG("server=%u ABCD=%u 1122=%u ops=%x ccc=0000", server_id, service, property, value.operate_indication);
    state = STARTING;
    sf_wait("service", SF_TIMEOUT);
    return sf_ok("start_service", ssaps_start_service(server_id, service));
}

void role_reset(void)
{
    pending = subscribed = have_seq = false;
    echo.len = 0;
    config[0] = 0;
    state = BACKOFF;
    sf_wait("restart_adv", 700);
}

static void advertise(void)
{
    static sle_announce_param_t params = {
        .announce_handle = ADV, .announce_mode = SLE_ANNOUNCE_MODE_CONNECTABLE_SCANABLE,
        .announce_gt_role = SLE_ANNOUNCE_ROLE_T_CAN_NEGO, .announce_level = SLE_ANNOUNCE_LEVEL_NORMAL,
        .announce_channel_map = 7, .announce_interval_min = 200, .announce_interval_max = 200,
        .conn_interval_min = 100, .conn_interval_max = 100, .conn_supervision_timeout = 500
    };
    static uint8_t payload[8 + sizeof(SF_NAME) - 1] = {
        2, 1, SLE_ANNOUNCE_LEVEL_NORMAL, 2, 2, 0, sizeof(SF_NAME), 0x0B
    };
    static uint8_t response[] = {2, 0x0C, 10};
    static sle_announce_data_t data = { .announce_data = payload, .announce_data_len = sizeof(payload),
                                        .seek_rsp_data = response, .seek_rsp_data_len = sizeof(response) };
    memcpy(payload + 8, SF_NAME, sizeof(SF_NAME) - 1);
    if (++failures > 5) {
        state = HALTED;
        LOG("adv retries exhausted");
        return;
    }
    state = ADVERTISING;
    sf_wait("adv", SF_TIMEOUT);
    if (!sf_ok("adv_param", sle_set_announce_param(ADV, &params)) ||
        !sf_ok("adv_data", sle_set_announce_data(ADV, &data)) ||
        !sf_ok("adv_start", sle_start_announce(ADV))) {
        role_reset();
    }
}

bool role_accept(const sf_event *e)
{
    (void)e;
    return state == LISTEN || state == ADVERTISING || state == BACKOFF;
}

static bool respond(const sf_event *e, uint8_t *value, uint16_t len)
{
    static ssaps_send_rsp_t rsp;
    if (!e->respond) {
        return !e->authorize;
    }
    rsp = (ssaps_send_rsp_t){ .request_id = e->request, .value = value, .value_len = len };
    return sf_ok("response", ssaps_send_response(server_id, e->conn, &rsp));
}

static bool handle_request(const sf_event *e)
{
    LOG("req=%u id=%u h=%u type=%u rsp=%u auth=%u rc=%x", e->request, e->id, e->handle,
        e->type, e->respond, e->authorize, e->status);
    if (e->status || e->handle != property || e->id != server_id) {
        return false;
    }
    if (e->type == SF_CCC) {
        if (e->kind == READ) {
            return respond(e, config, 2);
        }
        const uint8_t *bytes = e->frame.bytes;
        if (e->frame.len != 2 || bytes[1] || bytes[0] > 1) {
            return false;
        }
        config[0] = bytes[0];
        subscribed = config[0] == 1;
        LOG("ccc=%u", config[0]);
        return respond(e, NULL, 0);
    }
    if (e->type != SF_VALUE || !subscribed) {
        return false;
    }
    if (e->kind == WRITE) {
        uint8_t seq = e->frame.bytes[4];
        sf_dump("write_rx", &e->frame);
        if (pending || !sf_matches(&e->frame, SF_WRITE, seq)) {
            return false;
        }
        if (have_seq && seq != (uint8_t)(echo.bytes[4] + 1)) {
            LOG("sequence_error last=%u got=%u", echo.bytes[4], seq);
            return false;
        }
        echo = e->frame;
        pending = have_seq = true;
        ++writes;
        return respond(e, NULL, 0);
    }
    if (!pending || !respond(e, echo.bytes, echo.len)) {
        return false;
    }
    sf_dump("read_expected", &echo);
    ++reads;
    pending = false;
    sf_encode(&report, SF_NOTIFY, echo.bytes[4]);
    static ssaps_ntf_ind_t ntf;
    ntf = (ssaps_ntf_ind_t){ .handle = property, .type = SF_VALUE,
                             .value = report.bytes, .value_len = report.len };
    sf_dump("notify_tx", &report);
    if (!sf_ok("notify", ssaps_notify_indicate(server_id, e->conn, &ntf))) {
        return false;
    }
    LOG("write_rx=%u read_req=%u notify_submit=%u", writes, reads, ++notifications);
    return true;
}

void role_event(const sf_event *e)
{
    if (e->kind == ENABLED && state == BOOT) {
        if (!sf_ok("enabled", e->status) || !start_service()) {
            state = HALTED;
            sf_wait(NULL, 0);
        }
    } else if (e->kind == STARTED && state == STARTING) {
        if (sf_ok("started", e->status) && e->handle == service && e->id == server_id) {
            advertise();
        }
    } else if (e->kind == RADIO_ON && state == ADVERTISING) {
        if (sf_ok("adv_cb " SF_NAME, e->status)) {
            state = LISTEN;
            failures = 0;
            sf_wait("listen", 15000);
        } else {
            role_reset();
        }
    } else if (e->kind == RADIO_OFF) {
        sf_ok("adv_end", e->status);
        if (state == LISTEN) {
            role_reset();
        }
    } else if (e->kind == CONNECTED) {
        state = ONLINE;
        sf_wait("session", 30000);
    } else if (state == ONLINE && (e->kind == WRITE || e->kind == READ)) {
        if (!handle_request(e)) {
            sf_disconnect("invalid_request");
        } else {
            sf_wait("traffic", 15000);
        }
    }
}

void role_timeout(void)
{
    if (state == BACKOFF || state == ADVERTISING) {
        advertise();
    } else if (state == LISTEN) {
        sf_wait("listen", 15000);
    } else if (state == ONLINE) {
        sf_disconnect("idle");
    } else {
        state = HALTED;
        LOG("startup timeout");
    }
}

static void bearpi_server_entry(void)
{
    static sle_announce_seek_callbacks_t radio = {
        .announce_enable_cb = advertised, .announce_disable_cb = stopped,
        .announce_terminal_cb = terminal
    };
#ifdef SF_FSR_SLE
    if (bearpi_fsr_start()) {
        sf_start("SF-D5-BEARPI-FSR-SLE-01", &radio);
    }
#else
    sf_start("SF-D5-BEARPI-SERVER-02", &radio);
#endif
}

app_run(bearpi_server_entry);
