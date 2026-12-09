#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/logging/log.h>

#include "fccu_config.h"
#include "fccu_events.h"

#include "core/fccu_controller.h"
#include "core/fccu_flow.h"

#include "bsp/fccu_actuators.h"
#include "bsp/fccu_button.h"
#include "bsp/fccu_sensors.h"
#include "bsp/fccu_watchdog.h"
#include "bsp/system_status.h"
#include "bsp/fccu_storage.h"

#include "comm/fccu_can.h"

LOG_MODULE_REGISTER(fccu_main, LOG_LEVEL_INF);

K_MSGQ_DEFINE(fccu_event_q, sizeof(fccu_event_t), 16, 4);
atomic_t fccu_crit_flags = ATOMIC_INIT(0);

static fccu_controller_t ctrl;

static const fccu_controller_hal_t board_hal = {
        .set_main_valve            = fccu_actuators_set_main_valve,
        .set_purge_valve           = fccu_actuators_set_purge_valve,
        .schedule_purge_close      = fccu_actuators_schedule_purge_close,
        .set_fan_duty              = fccu_actuators_set_fan_duty,
        .emergency_stop            = fccu_actuators_emergency_stop,
        .can_send_state            = fccu_can_send_state,
        .can_send_telemetry        = fccu_can_send_telemetry,
        .can_get_mcu_fc_voltage_mv = fccu_can_get_mcu_fc_voltage_mv,
        .sensors_read_all          = fccu_sensors_read_all,
        .sensors_read_temp         = fccu_sensors_read_temp,
        .sensors_read_slow         = fccu_sensors_read_slow,
        .sensors_get_flow_snapshot = fccu_sensors_get_flow_snapshot,
        .storage_load              = fccu_storage_load,
        .storage_save              = fccu_storage_save
};

static void flow_fast_thread_fn(void *p1, void *p2, void *p3) {
    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    int64_t next_tick_ms = k_uptime_get();

    while (1) {
        fccu_flow_snapshot_t snap;
        fccu_sensors_get_flow_snapshot(&snap);
        uint32_t flow_x1000 = fccu_flow_calc_x1000_from_period_us(snap.effective_period_us);
        fccu_can_send_flow_fast(flow_x1000);

        next_tick_ms += FCCU_FLOW_FAST_PERIOD_MS;
        int64_t rem_ms = next_tick_ms - k_uptime_get();
        if (rem_ms > 0) {
            k_sleep(K_MSEC((uint32_t)rem_ms));
        } else {
            next_tick_ms = k_uptime_get();
            k_yield();
        }
    }
}

K_THREAD_DEFINE(flow_fast_tid, 1024, flow_fast_thread_fn, NULL, NULL, NULL, 6, 0, 100);

int main(void) {
    init_system_status();
    fccu_controller_init(&ctrl, &board_hal);

    if (fccu_actuators_init() != 0 ||
        fccu_button_init() != 0 ||
        fccu_sensors_init() != 0 ||
        fccu_can_init() != 0 ||
        fccu_watchdog_init() != 0) {
        LOG_ERR("Hardware init failed! Entering safe halt.");
        fccu_actuators_emergency_stop();
        return -1;
    }

    if (fccu_storage_init() == 0) {
        (void)fccu_controller_load_settings(&ctrl);
    }

    uint32_t boot_ms = k_uptime_get_32();
    fccu_controller_start(&ctrl, boot_ms);

    LOG_INF("FCCU started in state=%u (fan duty=%u%%)",
            (unsigned int)ctrl.state_ctx.state, ctrl.fan_ctx.duty);

    fccu_event_t evt;

    while (1) {
        fccu_watchdog_feed();

        k_timeout_t wait_timeout = (atomic_get(&fccu_crit_flags) != 0) ? K_NO_WAIT : K_MSEC(5);
        if (k_msgq_get(&fccu_event_q, &evt, wait_timeout) == 0) {
            fccu_controller_handle_event(&ctrl, &evt);
            while (k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT) == 0) {
                fccu_controller_handle_event(&ctrl, &evt);
            }
        }

        uint32_t now_ms = k_uptime_get_32();
        fccu_controller_process_crit_flags(&ctrl, &fccu_crit_flags, now_ms);
        fccu_controller_tick(&ctrl, now_ms);
    }

    return 0;
}