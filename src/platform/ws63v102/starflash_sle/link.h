#ifndef SF_SLE_LINK_H
#define SF_SLE_LINK_H

#include "frame.h"
#include <string.h>
#include "sle_connection_manager.h"
#include "sle_device_discovery.h"
#include "sle_ssap_stru.h"
#include "sle_errcode.h"
#include "soc_osal.h"
#include "tcxo.h"

#define SF_OPS (SSAP_OPERATE_INDICATION_BIT_READ | SSAP_OPERATE_INDICATION_BIT_WRITE | \
                SSAP_OPERATE_INDICATION_BIT_NOTIFY)
#define SF_CCC SSAP_DESCRIPTOR_CLIENT_CONFIGURATION
#define SF_VALUE SSAP_PROPERTY_TYPE_VALUE
#define SF_TIMEOUT 8000U
#define LOG(fmt, ...) osal_printk("D53 ms=%u " fmt "\r\n", sf_now(), ##__VA_ARGS__)

typedef enum {
    DISABLED = -1,
    ENABLED, RADIO_ON, RADIO_OFF, MATCH, STARTED, CONNECTED, DISCONNECTED, AUTH, PAIRED, MTU,
    SERVICE, PROPERTY, FOUND, WRITE, READ, NOTIFY
} sf_kind;

typedef struct {
    sf_kind kind;
    errcode_t status;
    uint32_t at, ops;
    sle_addr_t addr;
    uint16_t conn, handle, end, request;
    uint8_t id, type, pair, reason;
    bool ccc, respond, authorize;
    sle_uuid_t uuid;
    sf_frame frame;
} sf_event;

typedef struct {
    sle_addr_t addr;
    uint32_t generation;
    uint16_t conn;
    bool up, pair_rejected;
} sf_link;

extern sf_link link_state;
extern ssap_exchange_info_t exchange;

static inline uint32_t sf_now(void)
{
    return (uint32_t)uapi_tcxo_get_ms();
}

static inline bool sf_same(const sle_addr_t *a, const sle_addr_t *b)
{
    return a->type == b->type && !memcmp(a->addr, b->addr, SLE_ADDR_LEN);
}

static inline uint16_t sf_uuid16(const sle_uuid_t *id)
{
    return id->len == 2 ? (uint16_t)(id->uuid[14] | (id->uuid[15] << 8)) : 0;
}

sle_uuid_t sf_uuid(uint16_t value);
void sf_post(sf_event event);
void sf_mtu(uint8_t id, uint16_t conn, ssap_exchange_info_t *info, errcode_t status);
void sf_dump(const char *op, const sf_frame *frame);
bool sf_ok(const char *op, errcode_t status);
void sf_wait(const char *phase, uint32_t duration);
void sf_disconnect(const char *why);
void sf_start(const char *tag, sle_announce_seek_callbacks_t *radio);

/* Exactly one role implements these task-context hooks. */
bool role_register(void);
bool role_accept(const sf_event *event);
void role_event(const sf_event *event);
void role_timeout(void);
void role_reset(void);

#endif
