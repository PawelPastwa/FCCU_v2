#include "core/fccu_controller.h"
#include "core/fccu_scaling.h"
#include "fccu_config.h"

#include <errno.h>
#include <string.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(fccu_controller, LOG_LEVEL_INF);

static void hal_send_state(const fccu_controller_t *ctrl) {
    if (ctrl->hal.can_send_state != NULL) {
        ctrl->hal.can_send_state((uint8_t)ctrl->state_ctx.state,
                                 ctrl->valves_ctx.main_valve,
                                 ctrl->valves_ctx.purge_valve,
                                 ctrl->fan_ctx.state,
                                 ctrl->fan_ctx.duty);
    }
}

static bool get_fan_temp_c(const fccu_controller_t *ctrl, uint8_t *out_temp_c) {
    if (ctrl == NULL || out_temp_c == NULL) {
        return false;
    }

#if FCCU_USE_FC_TEMP
    if (!ctrl->sensors_data.fc_temp_valid) {
        *out_temp_c = 0U;
        return false;
    }
    int16_t temp_x100 = ctrl->sensors_data.fc_temp_x100;
#else
    if (!ctrl->sensors_data.ambient_valid) {
        *out_temp_c = 0U;
        return false;
    }
    int16_t temp_x100 = ctrl->sensors_data.ambient_temp_x100;
#endif
    *out_temp_c = (temp_x100 > 0) ? (uint8_t)(temp_x100 / 100) : 0U;
    return true;
}

static void trigger_purge(fccu_controller_t *ctrl, uint32_t now_ms) {
    bool is_running = (ctrl->state_ctx.state == STATE_RUNNING);
    if (fccu_valves_start_purge(&ctrl->valves_ctx, is_running, now_ms)) {
        if (ctrl->hal.set_purge_valve != NULL) {
            ctrl->hal.set_purge_valve(1U);
        }
        if (ctrl->hal.schedule_purge_close != NULL) {
            ctrl->hal.schedule_purge_close(ctrl->valves_ctx.purge_duration_ms);
        }
        hal_send_state(ctrl);
    }
}

void fccu_controller_init(fccu_controller_t *ctrl, const fccu_controller_hal_t *hal) {
    if (ctrl == NULL) {
        return;
    }

    memset(ctrl, 0, sizeof(*ctrl));
    if (hal != NULL) {
        ctrl->hal = *hal;
    }

    fccu_state_init(&ctrl->state_ctx);
    fccu_valves_init(&ctrl->valves_ctx);
    fccu_fan_init(&ctrl->fan_ctx);
    fccu_flow_init(&ctrl->flow_ctx);
    ctrl->prev_state = STATE_INIT;
}

bool fccu_controller_load_settings(fccu_controller_t *ctrl) {
    if (ctrl == NULL || ctrl->hal.storage_load == NULL) {
        return false;
    }

    fccu_persisted_cfg_t cfg;
    if (!ctrl->hal.storage_load(&cfg)) {
        return false;
    }

    fccu_fan_set_settings(&ctrl->fan_ctx, cfg.fan_mode, cfg.fan_p_gain, cfg.fan_i_gain, cfg.fan_d_gain);
    fccu_fan_set_manual_duty(&ctrl->fan_ctx, cfg.fan_manual_on, cfg.fan_manual_duty);
    fccu_fan_resume(&ctrl->fan_ctx);

    fccu_valves_set_settings(&ctrl->valves_ctx,
                             cfg.purge_interval_s,
                             cfg.purge_duration_ms,
                             true,
                             cfg.purge_mode,
                             cfg.purge_voltage_threshold_mv,
                             cfg.purge_voltage_cooldown_s);

    LOG_INF("Restored Flash cfg: fan(mode=%u on=%u duty=%u P=%u I=%u D=%u) purge(mode=%u int=%us dur=%ums thr=%umV cd=%us)",
            ctrl->fan_ctx.mode, ctrl->fan_ctx.manual_state, ctrl->fan_ctx.manual_duty,
            ctrl->fan_ctx.p_gain, ctrl->fan_ctx.i_gain, ctrl->fan_ctx.d_gain,
            ctrl->valves_ctx.purge_mode, ctrl->valves_ctx.purge_interval_s, ctrl->valves_ctx.purge_duration_ms,
            ctrl->valves_ctx.purge_voltage_threshold_mv, ctrl->valves_ctx.purge_voltage_cooldown_s);
    return true;
}

int fccu_controller_save_settings(const fccu_controller_t *ctrl) {
    if (ctrl == NULL || ctrl->hal.storage_save == NULL) {
        return -ENODEV;
    }

    fccu_persisted_cfg_t cfg;
    memset(&cfg, 0, sizeof(cfg));
    cfg.fan_mode                   = ctrl->fan_ctx.mode;
    cfg.fan_manual_on              = ctrl->fan_ctx.manual_state;
    cfg.fan_manual_duty            = ctrl->fan_ctx.manual_duty;
    cfg.fan_p_gain                 = ctrl->fan_ctx.p_gain;
    cfg.fan_i_gain                 = ctrl->fan_ctx.i_gain;
    cfg.fan_d_gain                 = ctrl->fan_ctx.d_gain;
    cfg.purge_mode                 = ctrl->valves_ctx.purge_mode;
    cfg.purge_interval_s           = ctrl->valves_ctx.purge_interval_s;
    cfg.purge_duration_ms          = ctrl->valves_ctx.purge_duration_ms;
    cfg.purge_voltage_threshold_mv = ctrl->valves_ctx.purge_voltage_threshold_mv;
    cfg.purge_voltage_cooldown_s   = ctrl->valves_ctx.purge_voltage_cooldown_s;

    int rc = ctrl->hal.storage_save(&cfg);
    if (rc != 0) {
        LOG_ERR("Failed to save settings to Flash: %d", rc);
    } else {
        LOG_INF("Settings confirmed saved to Flash");
    }
    return rc;
}

void fccu_controller_start(fccu_controller_t *ctrl, uint32_t boot_ms) {
    if (ctrl == NULL) {
        return;
    }

    if (ctrl->hal.sensors_read_all != NULL) {
        ctrl->hal.sensors_read_all(&ctrl->sensors_data);
    }

    fccu_state_t boot_state = fccu_state_step(&ctrl->state_ctx, boot_ms);

    if (boot_state == STATE_RUNNING) {
        uint8_t temp_c = 0U;
        bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
        fccu_valves_sync_purge_timer(&ctrl->valves_ctx, boot_ms);
        fccu_fan_resume(&ctrl->fan_ctx);
        fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
        if (ctrl->hal.set_fan_duty != NULL) {
            ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
        }
    } else {
        if (ctrl->hal.emergency_stop != NULL) {
            ctrl->hal.emergency_stop();
        }
    }

    hal_send_state(ctrl);

    ctrl->prev_state          = boot_state;
    ctrl->last_10ms_tick_ms   = boot_ms;
    ctrl->last_50ms_tick_ms   = boot_ms;
    ctrl->last_100ms_tick_ms  = boot_ms;
    ctrl->last_1000ms_tick_ms = boot_ms;
}

void fccu_controller_handle_event(fccu_controller_t *ctrl, const fccu_event_t *evt) {
    if (ctrl == NULL || evt == NULL) {
        return;
    }

    switch (evt->type) {
        case FCCU_EVT_CAN_SYSTEM_ENABLE:
            fccu_state_set_enable(&ctrl->state_ctx, evt->data.u8_val, evt->timestamp_ms);
            break;

        case FCCU_EVT_CAN_MAIN_VALVE: {
            fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
            uint8_t prev_main = ctrl->valves_ctx.main_valve;
            fccu_valves_set_main(&ctrl->valves_ctx, evt->data.u8_val);
            if (prev_main == 0U && ctrl->valves_ctx.main_valve == 1U) {
                fccu_valves_sync_purge_timer(&ctrl->valves_ctx, evt->timestamp_ms);
            }
            if (ctrl->state_ctx.state == STATE_RUNNING) {
                if (ctrl->hal.set_main_valve != NULL) {
                    ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
                }
                hal_send_state(ctrl);
            }
            break;
        }

        case FCCU_EVT_CAN_MANUAL_PURGE:
            fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
            trigger_purge(ctrl, evt->timestamp_ms);
            break;

        case FCCU_EVT_CAN_FAN_CMD:
            fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
            fccu_fan_set_manual_duty(&ctrl->fan_ctx, evt->data.fan_cmd.on, evt->data.fan_cmd.duty);
            (void)fccu_controller_save_settings(ctrl);
            if (ctrl->state_ctx.state == STATE_RUNNING) {
                if (ctrl->hal.set_fan_duty != NULL) {
                    ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
                }
                hal_send_state(ctrl);
            }
            break;

        case FCCU_EVT_CAN_FAN_SETTINGS:
            fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
            fccu_fan_set_settings(&ctrl->fan_ctx,
                                  evt->data.fan_settings.mode,
                                  evt->data.fan_settings.p_gain,
                                  evt->data.fan_settings.i_gain,
                                  evt->data.fan_settings.d_gain);
            (void)fccu_controller_save_settings(ctrl);
            if (ctrl->state_ctx.state == STATE_RUNNING) {
                uint8_t temp_c = 0U;
                bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
                fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
                if (ctrl->hal.set_fan_duty != NULL) {
                    ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
                }
                hal_send_state(ctrl);
            }
            break;

        case FCCU_EVT_CAN_VALVE_SETTINGS:
            fccu_state_notify_can_rx(&ctrl->state_ctx, evt->timestamp_ms);
            fccu_valves_set_settings(&ctrl->valves_ctx,
                                     evt->data.valve_settings.interval_s,
                                     evt->data.valve_settings.duration_ms,
                                     (evt->data.valve_settings.has_voltage_cfg != 0U),
                                     evt->data.valve_settings.mode,
                                     evt->data.valve_settings.voltage_threshold_mv,
                                     evt->data.valve_settings.voltage_cooldown_s);
            (void)fccu_controller_save_settings(ctrl);
            break;

        case FCCU_EVT_BTN_SINGLE_CLICK:
            if (ctrl->state_ctx.state == STATE_RUNNING) {
                uint8_t prev_main = ctrl->valves_ctx.main_valve;
                fccu_valves_toggle_main(&ctrl->valves_ctx);
                if (prev_main == 0U && ctrl->valves_ctx.main_valve == 1U) {
                    fccu_valves_sync_purge_timer(&ctrl->valves_ctx, evt->timestamp_ms);
                }
                if (ctrl->hal.set_main_valve != NULL) {
                    ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
                }
                hal_send_state(ctrl);
            }
            break;

        case FCCU_EVT_BTN_DOUBLE_CLICK:
            trigger_purge(ctrl, evt->timestamp_ms);
            break;

        case FCCU_EVT_PURGE_TIMEOUT:
            fccu_valves_close_purge(&ctrl->valves_ctx);
            if (ctrl->hal.set_purge_valve != NULL) {
                ctrl->hal.set_purge_valve(0U);
            }
            hal_send_state(ctrl);
            break;

        default:
            break;
    }
}

void fccu_controller_process_crit_flags(fccu_controller_t *ctrl, atomic_t *crit_flags, uint32_t now_ms) {
    if (ctrl == NULL || crit_flags == NULL) {
        return;
    }

    if (atomic_test_and_clear_bit(crit_flags, FCCU_CRIT_STOP_BIT)) {
        fccu_state_set_enable(&ctrl->state_ctx, 0U, now_ms);
    }

    if (atomic_test_and_clear_bit(crit_flags, FCCU_CRIT_PURGE_DONE_BIT)) {
        fccu_valves_close_purge(&ctrl->valves_ctx);
        if (ctrl->hal.set_purge_valve != NULL) {
            ctrl->hal.set_purge_valve(0U);
        }
        hal_send_state(ctrl);
    }
}

void fccu_controller_tick(fccu_controller_t *ctrl, uint32_t now_ms) {
    if (ctrl == NULL) {
        return;
    }

    fccu_state_t curr_state = fccu_state_step(&ctrl->state_ctx, now_ms);

#if FCCU_ENABLE_CAN_FAILSAFE
    if (fccu_state_check_failsafe(&ctrl->state_ctx, now_ms)) {
        LOG_WRN("CAN failsafe triggered (%u ms timeout) -> STOPPED", FCCU_CAN_TIMEOUT_MS);
        curr_state = ctrl->state_ctx.state;
    }
#endif

    /* 1. Reakcja na zmianę stanu */
    if (ctrl->prev_state != curr_state) {
        if (curr_state == STATE_RUNNING) {
            uint8_t temp_c = 0U;
            bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
            fccu_valves_sync_purge_timer(&ctrl->valves_ctx, now_ms);
            fccu_fan_resume(&ctrl->fan_ctx);
            fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
            if (ctrl->hal.set_fan_duty != NULL) {
                ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
            }
        } else {
            fccu_valves_reset_outputs(&ctrl->valves_ctx);
            fccu_fan_stop(&ctrl->fan_ctx);
            if (ctrl->hal.emergency_stop != NULL) {
                ctrl->hal.emergency_stop();
            }
        }
        hal_send_state(ctrl);
        ctrl->last_10ms_tick_ms = now_ms;
        ctrl->prev_state = curr_state;
    }

    /* 2. Wykonanie wyjść zależnie od stanu */
    if (curr_state == STATE_STOPPED || curr_state == STATE_INIT) {
        fccu_valves_reset_outputs(&ctrl->valves_ctx);
        fccu_fan_stop(&ctrl->fan_ctx);
        if (ctrl->hal.emergency_stop != NULL) {
            ctrl->hal.emergency_stop();
        }
    } else if (curr_state == STATE_RUNNING) {
        if (ctrl->hal.set_main_valve != NULL) {
            ctrl->hal.set_main_valve(ctrl->valves_ctx.main_valve);
        }

        int32_t mcu_fc_v_mv = 0;
        bool mcu_fc_v_valid = (ctrl->hal.can_get_mcu_fc_voltage_mv != NULL)
                              ? ctrl->hal.can_get_mcu_fc_voltage_mv(&mcu_fc_v_mv, now_ms)
                              : false;

        if (fccu_valves_check_auto_purge(&ctrl->valves_ctx, true, now_ms, mcu_fc_v_valid, mcu_fc_v_mv)) {
            if (ctrl->hal.set_purge_valve != NULL) {
                ctrl->hal.set_purge_valve(1U);
            }
            if (ctrl->hal.schedule_purge_close != NULL) {
                ctrl->hal.schedule_purge_close(ctrl->valves_ctx.purge_duration_ms);
            }
            hal_send_state(ctrl);
        }
    }

    /* 3. Co 10 ms (100 Hz): wysyłka stanu FCCU (0x500) */
    if ((now_ms - ctrl->last_10ms_tick_ms) >= FCCU_STATE_TX_PERIOD_MS) {
        ctrl->last_10ms_tick_ms += FCCU_STATE_TX_PERIOD_MS;
        if ((now_ms - ctrl->last_10ms_tick_ms) >= FCCU_STATE_TX_PERIOD_MS) {
            ctrl->last_10ms_tick_ms = now_ms;
        }
        hal_send_state(ctrl);
    }

    /* 4. Co 100 ms (10 Hz): pomiar temperatury termistora ogniwa (przed krokiem wentylatora) */
    if ((now_ms - ctrl->last_100ms_tick_ms) >= FCCU_TEMP_READ_PERIOD_MS) {
        ctrl->last_100ms_tick_ms += FCCU_TEMP_READ_PERIOD_MS;
        if ((now_ms - ctrl->last_100ms_tick_ms) >= FCCU_TEMP_READ_PERIOD_MS) {
            ctrl->last_100ms_tick_ms = now_ms;
        }
        if (ctrl->hal.sensors_read_temp != NULL) {
            ctrl->hal.sensors_read_temp(&ctrl->sensors_data);
        }
    }

    /* 5. Co 50 ms (20 Hz): przeliczenie sterowania wentylatorem na najświeższym pomiarze */
    if ((now_ms - ctrl->last_50ms_tick_ms) >= FCCU_FAN_STEP_PERIOD_MS) {
        ctrl->last_50ms_tick_ms += FCCU_FAN_STEP_PERIOD_MS;
        if ((now_ms - ctrl->last_50ms_tick_ms) >= FCCU_FAN_STEP_PERIOD_MS) {
            ctrl->last_50ms_tick_ms = now_ms;
        }
        if (curr_state == STATE_RUNNING) {
            uint8_t temp_c = 0U;
            bool temp_valid = get_fan_temp_c(ctrl, &temp_c);
            fccu_fan_step(&ctrl->fan_ctx, true, temp_valid, temp_c);
            if (ctrl->hal.set_fan_duty != NULL) {
                ctrl->hal.set_fan_duty(ctrl->fan_ctx.duty);
            }
        }
    }

    /* 6. Co 1000 ms (1 Hz): BME280, dodatkowe ADC, objętość H2 i pozostała telemetria CAN */
    if ((now_ms - ctrl->last_1000ms_tick_ms) >= FCCU_SLOW_TELEMETRY_PERIOD_MS) {
        ctrl->last_1000ms_tick_ms += FCCU_SLOW_TELEMETRY_PERIOD_MS;
        if ((now_ms - ctrl->last_1000ms_tick_ms) >= FCCU_SLOW_TELEMETRY_PERIOD_MS) {
            ctrl->last_1000ms_tick_ms = now_ms;
        }

        if (ctrl->hal.sensors_read_slow != NULL) {
            ctrl->hal.sensors_read_slow(&ctrl->sensors_data);
        }

#if FCCU_USE_FC_TEMP
        if (ctrl->sensors_data.fc_temp_valid) {
            LOG_INF("FC temp: %d mV -> %d.%02d C",
                    ctrl->sensors_data.fc_temp_mv,
                    ctrl->sensors_data.fc_temp_x100 / 100,
                    (ctrl->sensors_data.fc_temp_x100 < 0 ? -ctrl->sensors_data.fc_temp_x100 : ctrl->sensors_data.fc_temp_x100) % 100);
        } else {
            LOG_WRN("FC temp invalid (adc=%d mV)", ctrl->sensors_data.fc_temp_mv);
        }
#endif

        fccu_flow_snapshot_t flow_snap = {0};
        if (ctrl->hal.sensors_get_flow_snapshot != NULL) {
            ctrl->hal.sensors_get_flow_snapshot(&flow_snap);
        }
        fccu_flow_update_fast(&ctrl->flow_ctx, flow_snap.effective_period_us, flow_snap.total_pulses);

        if (ctrl->hal.can_send_telemetry != NULL) {
            fccu_telemetry_t tel = {
                    .state                 = curr_state,
                    .main_valve            = ctrl->valves_ctx.main_valve,
                    .purge_valve           = ctrl->valves_ctx.purge_valve,
                    .fan_state             = ctrl->fan_ctx.state,
                    .fan_duty              = ctrl->fan_ctx.duty,
                    .total_volume_x1000    = ctrl->flow_ctx.total_volume_x1000,
                    .lp_pressure_x100      = calc_pressure_x100(ctrl->sensors_data.lp_pressure_mv, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100),
                    .hp_pressure_x100      = calc_pressure_x100(ctrl->sensors_data.hp_pressure_mv, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100),
                    .fc_voltage_x100       = calc_fc_voltage_x100(ctrl->sensors_data.fc_voltage_mv),
                    .fc_current_x100       = calc_fc_current_x100(ctrl->sensors_data.fc_current_mv),
                    .fc_temp_x100          = ctrl->sensors_data.fc_temp_x100,
                    .ambient_temp_x100     = ctrl->sensors_data.ambient_temp_x100,
                    .ambient_humidity_x100 = ctrl->sensors_data.ambient_humidity_x100,
                    .ambient_pressure_x100 = ctrl->sensors_data.ambient_pressure_x100
            };
            ctrl->hal.can_send_telemetry(&tel);
        }
    }
}