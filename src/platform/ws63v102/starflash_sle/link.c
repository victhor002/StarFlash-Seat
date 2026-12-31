#include "link.h"
#include "app_init.h"

#define CAPACITY 24U
static sf_event events[CAPACITY];
static unsigned head, count, dropped;
static uint32_t deadline;
static const char *waiting;
static const char *firmware;
static sle_announce_seek_callbacks_t *discovery;
static unsigned disconnects;
sf_link link_state;
ssap_exchange_info_t exchange = { .mtu_size = 300, .version = 1 };

sle_uuid_t sf_uuid(uint16_t value)
{
    sle_uuid_t id = { .len = 2, .uuid = {0x37,0xBE,0xA8,0x80,0xFC,0x70,0x11,0xEA,0xB7,0x20} };
    id.uuid[14] = (uint8_t)value;
    id.uuid[15] = (uint8_t)(value >> 8);
    return id;
}

/* Single core. Store values only. The SLE service frees callback storage on return. */
void sf_post(sf_event event)
{
    event.at = sf_now();
    unsigned key = osal_irq_lock();
    if (count == CAPACITY) {
        dropped++;
    } else {
        events[(head + count) % CAPACITY] = event;
        count++;
    }
    osal_irq_restore(key);
}

static bool take(sf_event *event, unsigned *lost)
{
    unsigned key = osal_irq_lock();
    *lost = dropped;
    dropped = 0;
    bool ready = count != 0;
    if (ready) {
        *event = events[head];
        head = (head + 1) % CAPACITY;
        count--;
    }
    osal_irq_restore(key);
    return ready;
}

static void enabled(errcode_t status)
{
    sf_post((sf_event){ .kind = ENABLED, .status = status });
}

static void connected(uint16_t conn, const sle_addr_t *addr, sle_acb_state_t state,
                      sle_pair_state_t pair, sle_disc_reason_t reason)
{
    if (addr && state != SLE_ACB_STATE_NONE) {
        sf_post((sf_event){ .kind = state == SLE_ACB_STATE_CONNECTED ? CONNECTED : DISCONNECTED,
                            .conn = conn, .addr = *addr, .pair = pair, .reason = reason });
    }
}

static void paired(uint16_t conn, const sle_addr_t *addr, errcode_t status)
{
    if (addr) {
        sf_post((sf_event){ .kind = PAIRED, .conn = conn, .addr = *addr, .status = status });
    }
}

static void authenticated(uint16_t conn, const sle_addr_t *addr, errcode_t status,
                          const sle_auth_info_evt_t *info)
{
    (void)info;
    if (addr) {
        sf_post((sf_event){ .kind = AUTH, .conn = conn, .addr = *addr, .status = status });
    }
}

void sf_mtu(uint8_t id, uint16_t conn, ssap_exchange_info_t *info, errcode_t status)
{
    sf_post((sf_event){ .kind = MTU, .conn = conn, .id = id, .status = status,
                        .ops = info ? info->mtu_size : 0, .end = info ? info->version : 0 });
}

void sf_dump(const char *op, const sf_frame *frame)
{
    const char digits[] = "0123456789ABCDEF";
    char hex[2 * SF_FRAME_MAX + 1] = {0};
    for (unsigned i = 0; i < frame->len && i < SF_FRAME_MAX; ++i) {
        hex[2*i] = digits[frame->bytes[i] >> 4];
        hex[2*i+1] = digits[frame->bytes[i] & 15];
    }
    LOG("gen=%u conn=%u %s seq=%u len=%u hex=%s", link_state.generation, link_state.conn,
        op, frame->bytes[4], frame->len, frame->len > SF_FRAME_MAX ? "oversize" : hex);
}

bool sf_ok(const char *op, errcode_t status)
{
    LOG("%s rc=%x", op, status);
    return status == ERRCODE_SLE_SUCCESS;
}

void sf_wait(const char *phase, uint32_t duration)
{
    waiting = phase;
    deadline = sf_now() + duration;
}

void sf_disconnect(const char *why)
{
    LOG("drop gen=%u reason=%s", link_state.generation, why);
    if (++disconnects > 3) {
        LOG("disconnect stalled, RST required");
        sf_wait(NULL, 0);
        return;
    }
    sf_wait("disconnect", SF_TIMEOUT);
    sf_ok("disconnect", sle_disconnect_remote_device(&link_state.addr));
}

static void dispatch(const sf_event *e)
{
    if (e->kind == CONNECTED) {
        if (disconnects) {
            sf_disconnect("late_connect");
            return;
        }
        if (link_state.up && e->conn == link_state.conn && sf_same(&e->addr, &link_state.addr)) {
            return;
        }
        if (link_state.up || !role_accept(e)) {
            sf_ok("reject_peer", sle_disconnect_remote_device(&e->addr));
            return;
        }
        link_state.up = true;
        link_state.pair_rejected = false;
        link_state.conn = e->conn;
        link_state.addr = e->addr;
        ++link_state.generation;
        LOG("up gen=%u conn=%u peer=target type=%u pair=%u", link_state.generation,
            e->conn, e->addr.type, e->pair);
    } else if (e->kind == DISCONNECTED) {
        if (!sf_same(&link_state.addr, &e->addr) || (link_state.up && e->conn != link_state.conn)) {
            return;
        }
        LOG("down gen=%u conn=%u reason=%x", link_state.generation, e->conn, e->reason);
        if (link_state.up || disconnects) {
            link_state.up = false;
            disconnects = 0;
            role_reset();
            return;
        }
    } else if (e->kind >= AUTH) {
        if (!link_state.up || e->conn != link_state.conn || disconnects) {
            return;
        }
        if (e->kind == PAIRED || e->kind == AUTH) {
            if (!sf_same(&link_state.addr, &e->addr)) {
                return;
            }
            if (!sf_ok(e->kind == AUTH ? "auth_cb" : "pair_cb", e->status)) {
                link_state.pair_rejected = e->kind == PAIRED && e->status == ERRCODE_SLE_PAIRING_REJECT;
                sf_disconnect("security");
                return;
            }
        } else if (e->kind == MTU) {
            LOG("mtu_cb id=%u mtu=%u version=%u rc=%x", e->id, e->ops, e->end, e->status);
        }
    }
    role_event(e);
}

static void poll_link(void)
{
    sf_event event;
    unsigned lost;
    for (unsigned i = 0; i < CAPACITY; ++i) {
        bool ready = take(&event, &lost);
        if (lost) {
            LOG("overflow lost=%u", lost);
            if (link_state.up && !disconnects) {
                sf_disconnect("overflow");
            }
        }
        if (!ready) {
            break;
        }
        dispatch(&event);
    }
    if (waiting && (int32_t)(sf_now() - deadline) >= 0) {
        const char *phase = waiting;
        waiting = NULL;
        if (disconnects) {
            sf_disconnect("timeout");
        } else {
            LOG("deadline=%s", phase);
            role_timeout();
        }
    }
}

static int worker(void *unused)
{
    static sle_connection_callbacks_t connection = {
        .connect_state_changed_cb = connected, .pair_complete_cb = paired,
        .auth_complete_cb = authenticated
    };
    (void)unused;
    LOG("%s start sdk=1.10.102", firmware);
    discovery->sle_enable_cb = enabled;
    if (!sf_ok("radio_callbacks", sle_announce_seek_register_callbacks(discovery)) ||
        !sf_ok("connection_callbacks", sle_connection_register_callbacks(&connection)) ||
        !role_register() || !sf_ok("enable_sle", enable_sle())) {
        return -1;
    }
    sf_wait("enable", SF_TIMEOUT);
    for (;;) {
        poll_link();
        osal_msleep(10);
    }
    return 0;
}

void sf_start(const char *tag, sle_announce_seek_callbacks_t *radio)
{
    firmware = tag;
    discovery = radio;
    osal_kthread_lock();
    osal_task *task = osal_kthread_create(worker, NULL, "SF_SLE", 8192);
    int status = -1;
    if (task) {
        status = osal_kthread_set_priority(task, 24);
        osal_kfree(task);
    }
    osal_kthread_unlock();
    if (status != OSAL_SUCCESS) {
        osal_printk("D53 task creation/priority rc=%d\r\n", status);
    }
}
