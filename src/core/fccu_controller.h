#ifndef INZYNIERKA_FCCU_CONTROLLER_H
#define INZYNIERKA_FCCU_CONTROLLER_H

#include <stdbool.h>
#include <stdint.h>
#include <zephyr/sys/atomic.h>

#include "fccu_events.h"
#include "core/fccu_state.h"
#include "core/fccu_valves.h"
#include "core/fccu_fan.h"
#include "core/fccu_flow.h"
#include "bsp/fccu_sensors.h"
#include "bsp/fccu_storage.h"
#include "comm/fccu_can.h"

typedef struct {
    void (*set_main_valve)(uint8_t state);
    void (*set_purge_valve)(uint8_t state);
    void (*schedule_purge_close)(uint16_t duration_ms);
    void (*set_fan_duty)(uint8_t duty_percent);
    void (*emergency_stop)(void);

    void (*can_send_state)(uint8_t state, uint8_t main_valve, uint8_t purge_valve,
                           uint8_t fan_state, uint8_t fan_duty);
    void (*can_send_telemetry)(const fccu_telemetry_t *tel);
    bool (*can_get_mcu_fc_voltage_mv)(int32_t *out_mv, uint32_t now_ms);

    void (*sensors_read_all)(fccu_sensors_data_t *out);
    void (*sensors_read_temp)(fccu_sensors_data_t *out);
    void (*sensors_read_slow)(fccu_sensors_data_t *out);
    void (*sensors_get_flow_snapshot)(fccu_flow_snapshot_t *out);

    bool (*storage_load)(fccu_persisted_cfg_t *out);
    int  (*storage_save)(const fccu_persisted_cfg_t *cfg);
} fccu_controller_hal_t;

typedef struct {
    fccu_state_ctx_t      state_ctx;
    fccu_valves_ctx_t     valves_ctx;
    fccu_fan_ctx_t        fan_ctx;
    fccu_flow_ctx_t       flow_ctx;
    fccu_sensors_data_t   sensors_data;

    fccu_state_t          prev_state;
    uint32_t              last_10ms_tick_ms;
    uint32_t              last_50ms_tick_ms;
    uint32_t              last_100ms_tick_ms;
    uint32_t              last_1000ms_tick_ms;

    fccu_controller_hal_t hal;
} fccu_controller_t;

void fccu_controller_init(fccu_controller_t *ctrl, const fccu_controller_hal_t *hal);
bool fccu_controller_load_settings(fccu_controller_t *ctrl);
int  fccu_controller_save_settings(const fccu_controller_t *ctrl);
void fccu_controller_start(fccu_controller_t *ctrl, uint32_t boot_ms);
void fccu_controller_handle_event(fccu_controller_t *ctrl, const fccu_event_t *evt);
void fccu_controller_process_crit_flags(fccu_controller_t *ctrl, atomic_t *crit_flags, uint32_t now_ms);
void fccu_controller_tick(fccu_controller_t *ctrl, uint32_t now_ms);

#endif //INZYNIERKA_FCCU_CONTROLLER_H