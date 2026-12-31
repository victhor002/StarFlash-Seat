/* Build twice with the installed sdkv102 headers. No controller or radio. */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "sle_connection_manager.h"
#include "sle_device_discovery.h"
#include "sle_ssap_client.h"
#include "sle_ssap_server.h"

static unsigned registrations, restarts, now, connects, drops, requests, replies;
static errcode_t connect_rc;
static sle_addr_t peer = { .addr = {1} };
static sle_connection_callbacks_t *cm;
static sle_announce_seek_callbacks_t *radio;
static ssapc_callbacks_t *client;
static ssaps_callbacks_t *server;

/* Stub just the platform, preserving the actual SSAP signatures. */
#define __SOC_OSAL_H__
#define APP_INIT_H
#define TCXO_H
#define osal_printk printf
#define OSAL_SUCCESS 0
#define app_run(fn) static void (*entry)(void) = fn
typedef int osal_task;
static int (*run)(void *);
static osal_task task;
static osal_task *osal_kthread_create(int (*fn)(void *), void *arg, const char *name, int size)
{
    assert(!arg && name && size > 0);
    run = fn;
    return &task;
}
static void osal_kthread_lock(void) {}
static void osal_kthread_unlock(void) {}
static int osal_kthread_set_priority(osal_task *t, int p) { return t && p ? 0 : -1; }
static void osal_kfree(osal_task *t) { assert(t); }
static unsigned osal_irq_lock(void) { return 0; }
static void osal_irq_restore(unsigned key) { assert(!key); }
static uint32_t uapi_tcxo_get_ms(void) { return now; }
#include <setjmp.h>
static jmp_buf loop;
static void osal_msleep(unsigned ms) { now += ms; longjmp(loop, 1); }

#include "link.c"
#ifdef TEST_SERVER
#include "server.c"
#ifdef SF_FSR_SLE
static bool gpio_ready;
bool bearpi_fsr_start(void) { return gpio_ready; }
#endif
#else
#include "client.c"
#endif

errcode_t sle_connection_register_callbacks(sle_connection_callbacks_t *p) { cm = p; return 0; }
errcode_t sle_announce_seek_register_callbacks(sle_announce_seek_callbacks_t *p) { radio = p; return 0; }
errcode_t enable_sle(void) { radio->sle_enable_cb(0); return 0; }
errcode_t ssapc_unregister_client(uint8_t id) { assert(id == 3 && !link_state.up); return 0; }
void ssapc_register_interbal_cbks(void)
{
    assert(!link_state.up && registrations < restarts);
    ++registrations;
}
errcode_t disable_sle(void)
{
    assert(!link_state.up);
    ++restarts;
    radio->sle_disable_cb(0);
    return 0;
}
errcode_t sle_disconnect_remote_device(const sle_addr_t *p) { assert(p); ++drops; return 0; }
errcode_t sle_connect_remote_device(const sle_addr_t *p) { assert(sf_same(p, &peer)); ++connects; return connect_rc; }
errcode_t sle_get_pair_state(const sle_addr_t *p, uint8_t *value)
{
    assert(sf_same(p, &peer));
    *value = SLE_PAIR_PAIRED;
    return 0;
}
errcode_t sle_pair_remote_device(const sle_addr_t *p) { assert(sf_same(p, &peer)); return 0; }
errcode_t sle_set_seek_param(sle_seek_param_t *p) { assert(p->seek_phys == 1); return 0; }
errcode_t sle_start_seek(void) { radio->seek_enable_cb(0); return 0; }
errcode_t sle_stop_seek(void) { radio->seek_disable_cb(0); return 0; }
errcode_t ssapc_register_callbacks(ssapc_callbacks_t *p) { client = p; return 0; }
errcode_t ssapc_register_client(sle_uuid_t *u, uint8_t *id) { assert(u); *id = 3; return 0; }
errcode_t ssapc_exchange_info_req(uint8_t id, uint16_t c, ssap_exchange_info_t *p)
{
    assert(id == 3 && registrations == restarts);
    client->exchange_info_cb(0, c, p, 0);
    return 0;
}
errcode_t ssapc_find_structure(uint8_t id, uint16_t c, ssapc_find_structure_param_t *p)
{
    assert(id == 3 && c == 8 && p->start_hdl && p->end_hdl >= p->start_hdl);
    return 0;
}
errcode_t ssapc_write_req(uint8_t id, uint16_t c, ssapc_write_param_t *p)
{
    assert(id == 3 && c == 8 && p->handle == 17);
    assert(p->type == SF_VALUE || (p->type == SF_CCC && p->data_len == 2 && p->data[0] == 1 && !p->data[1]));
    ++requests;
    return 0;
}
errcode_t ssapc_read_req(uint8_t id, uint16_t c, uint16_t h, uint8_t type)
{
    assert(id == 3 && c == 8 && h == 17 && type == SF_VALUE);
    return 0;
}
errcode_t ssaps_register_callbacks(ssaps_callbacks_t *p) { server = p; return 0; }
errcode_t ssaps_register_server(sle_uuid_t *u, uint8_t *id) { assert(u); *id = 2; return 0; }
errcode_t ssaps_set_info(uint8_t id, ssap_exchange_info_t *p) { assert(id == 2 && p->mtu_size); return 0; }
errcode_t ssaps_add_service_sync(uint8_t id, sle_uuid_t *u, bool primary, uint16_t *h)
{
    assert(primary && id == 2 && sf_uuid16(u) == SF_SERVICE);
    *h = 15;
    return 0;
}
errcode_t ssaps_add_property_sync(uint8_t id, uint16_t s, ssaps_property_info_t *p, uint16_t *h)
{
    assert(id == 2 && s == 15 && sf_uuid16(&p->uuid) == SF_PROPERTY && p->operate_indication == SF_OPS);
    /* sdkv102 check_property_info rejects combinations above 0x100. */
    assert(p->operate_indication < SSAP_OPERATE_INDICATION_MAX);
    *h = 17;
    return 0;
}
errcode_t ssaps_add_descriptor_sync(uint8_t id, uint16_t s, uint16_t h, ssaps_desc_info_t *p)
{
    assert(id == 2 && s == 15 && h == 17 && p->type == SF_CCC && p->value_len == 2 && !p->value[0]);
    return 0;
}
errcode_t ssaps_start_service(uint8_t id, uint16_t s) { server->start_service_cb(id, s, 0); return 0; }
errcode_t sle_set_announce_data(uint8_t id, const sle_announce_data_t *p)
{
    assert(id == 1 && sf_target(p->announce_data, p->announce_data_len));
    return 0;
}
errcode_t sle_set_announce_param(uint8_t id, const sle_announce_param_t *p) { assert(id == p->announce_handle); return 0; }
errcode_t sle_start_announce(uint8_t id) { radio->announce_enable_cb(id, 0); return 0; }
errcode_t ssaps_notify_indicate(uint8_t id, uint16_t c, ssaps_ntf_ind_t *p)
{
    assert(id == 2 && c == 8 && p->handle == 17 && p->value[3] == SF_NOTIFY);
    ++requests;
    return 0;
}
errcode_t ssaps_send_response(uint8_t id, uint16_t c, ssaps_send_rsp_t *p)
{
    assert(id == 2 && c == 8 && p->request_id == 42 && !p->status && p->value_len == 9);
    ++replies;
    return 0;
}

static void advance(unsigned ms)
{
    now += ms;
    poll_link();
    poll_link();
}

static void connection(sle_acb_state_t s, sle_pair_state_t pair)
{
    cm->connect_state_changed_cb(8, &peer, s, pair, SLE_DISCONNECT_BY_REMOTE);
    poll_link();
}

#ifdef TEST_SERVER
static void scenario(void)
{
    assert(state == LISTEN);
    connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_NONE);
    uint8_t enable[] = {1, 0};
    ssaps_req_write_cb_t w = { .handle = 17, .type = SF_CCC, .value = enable, .length = 2 };
    server->write_request_cb(2, 8, &w, 0);
    enable[0] = 0;
    poll_link();
    assert(subscribed);
    for (unsigned i = 255; i <= 256; ++i) {
        sf_frame f;
        sf_encode(&f, SF_WRITE, (uint8_t)i);
        w.type = SF_VALUE;
        w.value = f.bytes;
        w.length = f.len;
        server->write_request_cb(2, 8, &w, 0);
        memset(&f, 0, sizeof(f));
        ssaps_req_read_cb_t r = { .handle = 17, .request_id = 42, .need_rsp = i == 256 };
        server->read_request_cb(2, 8, &r, 0);
        poll_link();
    }
    assert(requests == 2 && replies == 1 && !drops);
    connection(SLE_ACB_STATE_DISCONNECTED, SLE_PAIR_PAIRED);
    assert(!subscribed && !echo.len);
    advance(700);
    assert(state == LISTEN);
    connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_PAIRED);
    advance(30001);
    assert(drops == 1);
}
#else
static void select_peer(void)
{
    sf_post((sf_event){ .kind = MATCH, .addr = peer });
    poll_link();
    advance(600);
    assert(state == CONNECTING);
}

static void scenario(void)
{
    assert(state == SCANNING);
    uint8_t adv[] = "\016\013" SF_NAME;
    sle_seek_result_info_t result = { .addr = peer, .data = adv, .data_length = sizeof(adv)-1 };
    adv[2] = 'X';
    radio->seek_result_cb(&result);
    poll_link();
    assert(state == SCANNING);
    adv[2] = 'S';
    radio->seek_result_cb(&result);
    result.addr.addr[0]++;
    radio->seek_result_cb(&result);
    poll_link();
    advance(600);
    assert(!connects && state == BACKOFF);
    advance(1000);
    connect_rc = 1;
    sf_post((sf_event){ .kind = MATCH, .addr = peer });
    poll_link();
    advance(600);
    assert(state == BACKOFF);
    connect_rc = 0;
    advance(1000);
    select_peer();
    connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_NONE);
    assert(state == PAIRING);
    cm->pair_complete_cb(8, &peer, 0);
    cm->pair_complete_cb(8, &peer, 0);
    poll_link();
    assert(state == SERVICES);
    ssapc_find_service_result_t srv = { .uuid = sf_uuid(SF_SERVICE), .start_hdl = 15, .end_hdl = 19 };
    ssapc_find_structure_result_t done = { .type = SSAP_FIND_TYPE_PRIMARY_SERVICE };
    client->find_structure_cb(0, 8, &srv, 0);
    client->find_structure_cmp_cb(0, 8, &done, 0);
    poll_link();
    assert(state == PROPERTIES);
    ssapc_find_property_result_t prop = { .handle = 17, .uuid = sf_uuid(SF_PROPERTY),
                                         .operate_indication = SF_OPS, .descriptors_count = 1 };
    union {
        ssapc_find_property_result_t property;
        uint8_t storage[sizeof(ssapc_find_property_result_t) + 1];
    } result_prop = { .property = prop };
    result_prop.storage[offsetof(ssapc_find_property_result_t, descriptors_type)] = SF_CCC;
    client->ssapc_find_property_cbk(0, 8, &result_prop.property, 0);
    done.type = SSAP_FIND_TYPE_PROPERTY;
    client->find_structure_cmp_cb(0, 8, &done, 0);
    poll_link();
    assert(state == SUBSCRIBE);
    ssapc_write_result_t w = { .handle = 17, .type = SF_CCC };
    client->write_cfm_cb(0, 8, &w, 0);
    w.type = SF_VALUE;
    client->write_cfm_cb(0, 8, &w, 0);
    poll_link();
    assert(state == READING && requests == 2);
    sf_frame f;
    sf_encode(&f, SF_NOTIFY, 1);
    ssapc_handle_value_t data = { .handle = 17, .data = f.bytes, .data_len = f.len };
    data.handle = 0;
    client->notification_cb(0, 8, &data, 0);
    poll_link();
    assert(!session.notified);
    data.handle = 17;
    client->notification_cb(0, 8, &data, 0);
    client->notification_cb(0, 8, &data, 0);
    sf_encode(&f, SF_WRITE, 1);
    data.data_len = f.len;
    data.handle = 9;
    client->read_cfm_cb(0, 8, &data, 0);
    data.handle = 0;
    client->read_cfm_cb(0, 7, &data, 0);
    poll_link();
    assert(!session.read && !matched);
    client->read_cfm_cb(0, 8, &data, 0);
    memset(&f, 0, sizeof(f));
    poll_link();
    assert(matched == 1 && seq == 2 && drops == 1);
    connection(SLE_ACB_STATE_DISCONNECTED, SLE_PAIR_PAIRED);
    client->write_cfm_cb(0, 8, &w, 0);
    advance(1000);
    assert(!session.handle && requests == 2);
    select_peer();
    connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_PAIRED);
    assert(state == SERVICES);
    done.type = SSAP_FIND_TYPE_PRIMARY_SERVICE;
    client->find_structure_cmp_cb(0, 8, &done, 0);
    poll_link();
    assert(drops == 2);
    connection(SLE_ACB_STATE_DISCONNECTED, SLE_PAIR_PAIRED);
    advance(1000);
    select_peer();
    advance(15001);
    assert(drops == 3);
    connection(SLE_ACB_STATE_DISCONNECTED, SLE_PAIR_NONE);
    advance(1000);
    for (unsigned i = 0; i < 2; ++i) {
        select_peer();
        connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_NONE);
        cm->pair_complete_cb(8, &peer, ERRCODE_SLE_PAIRING_REJECT);
        poll_link();
        assert(drops == 4 + i && restarts == i);
        connection(SLE_ACB_STATE_DISCONNECTED, SLE_PAIR_NONE);
        assert(restarts == 1 && registrations == 1 && !session.handle && planned && seq == 2);
        advance(1000);
        assert(state == SCANNING);
    }
    select_peer();
    connection(SLE_ACB_STATE_CONNECTED, SLE_PAIR_NONE);
    cm->pair_complete_cb(8, &peer, 0);
    poll_link();
    assert(state == SERVICES && !session.handle && seq == 2);
}
#endif

int main(void)
{
    sf_frame f;
    assert(!sf_encode(NULL, 1, 1) && !sf_encode(&f, 3, 0));
    assert(!sf_target(NULL, 1) && !sf_target((uint8_t *)"\003X", 2));
    const uint8_t expected[] = {0x53,0x46,1,1,2,0,0xff,0x5a,0xa5};
    sf_copy(&f, expected, sizeof(expected));
    assert(sf_matches(&f, SF_WRITE, 2));
    f.len--;
    assert(!sf_matches(&f, SF_WRITE, 2));
    sf_copy(&f, expected, UINT16_MAX);
    assert(!sf_matches(&f, SF_WRITE, 2));
    for (unsigned i = 0; i < 256; ++i) {
        assert(sf_encode(&f, SF_NOTIFY, i) && sf_matches(&f, SF_NOTIFY, i));
        f.bytes[0] ^= 1;
        assert(!sf_matches(&f, SF_NOTIFY, i));
    }
    now = UINT32_MAX - 100;
#ifdef SF_FSR_SLE
    entry();
    assert(!run);
    gpio_ready = true;
#endif
    entry();
#ifdef SF_FSR_SLE
    assert(run && !strcmp(firmware, "SF-D5-BEARPI-FSR-SLE-01"));
#endif
    if (!setjmp(loop)) {
        run(NULL);
        assert(false);
    }
    scenario();
    puts("host PASS");
    return 0;
}
