#ifndef INZYNIERKA_FCCU_EVENTS_H
#define INZYNIERKA_FCCU_EVENTS_H

#include <errno.h>
#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

#define FCCU_CRIT_STOP_BIT       0
#define FCCU_CRIT_PURGE_DONE_BIT 1

typedef enum {
    FCCU_EVT_CAN_SYSTEM_ENABLE,
    FCCU_EVT_CAN_MAIN_VALVE,
    FCCU_EVT_CAN_MANUAL_PURGE,
    FCCU_EVT_CAN_FAN_CMD,
    FCCU_EVT_CAN_FAN_SETTINGS,
    FCCU_EVT_CAN_VALVE_SETTINGS,
    FCCU_EVT_BTN_SINGLE_CLICK,
    FCCU_EVT_BTN_DOUBLE_CLICK,
    FCCU_EVT_PURGE_TIMEOUT
} fccu_event_type_t;

typedef struct {
    fccu_event_type_t type;
    uint32_t          timestamp_ms;
    union {
        uint8_t u8_val;
        struct {
            uint8_t on;
            uint8_t duty;
        } fan_cmd;
        struct {
            uint8_t  mode;
            uint16_t p_gain;
            uint16_t i_gain;
            uint16_t d_gain;
        } fan_settings;
        struct {
            uint16_t interval_s;
            uint16_t duration_ms;
            uint8_t  has_voltage_cfg;
            uint8_t  mode;
            uint16_t voltage_threshold_mv;
            uint8_t  voltage_cooldown_s;
        } valve_settings;
    } data;
} fccu_event_t;

/* Globalna kolejka zdarzeń oraz flagi krytyczne zdefiniowane w main.c */
extern struct k_msgq fccu_event_q;
extern atomic_t      fccu_crit_flags;

static inline int fccu_event_post(const fccu_event_t *evt) {
    if (evt == NULL) {
        return -EINVAL;
    }

    /* K_NO_WAIT pozwala bezpiecznie wołać tę funkcję także z ISR */
    int ret = k_msgq_put(&fccu_event_q, evt, K_NO_WAIT);
    if (ret != 0) {
        if (evt->type == FCCU_EVT_CAN_SYSTEM_ENABLE && evt->data.u8_val == 0U) {
            atomic_set_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT);
        } else if (evt->type == FCCU_EVT_PURGE_TIMEOUT) {
            atomic_set_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT);
        }
    }
    return ret;
}

#endif //INZYNIERKA_FCCU_EVENTS_H