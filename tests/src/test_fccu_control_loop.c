#include <errno.h>
#include <string.h>
#include <zephyr/ztest.h>

#include "fccu_config.h"
#include "fccu_events.h"
#include "core/fccu_controller.h"

typedef struct {
    uint8_t  main_valve_state;
    uint8_t  purge_valve_state;
    uint8_t  fan_duty;
    uint16_t last_purge_schedule_ms;

    uint32_t set_main_calls;
    uint32_t set_purge_calls;
    uint32_t schedule_purge_calls;
    uint32_t set_fan_duty_calls;
    uint32_t emergency_stop_calls;

    uint32_t can_send_state_calls;
    uint8_t  last_tx_state;
    uint8_t  last_tx_main_valve;
    uint8_t  last_tx_purge_valve;
    uint8_t  last_tx_fan_state;
    uint8_t  last_tx_fan_duty;

    uint32_t         can_send_telemetry_calls;
    fccu_telemetry_t last_telemetry;

    bool    mcu_voltage_valid;
    int32_t mcu_voltage_mv;

    fccu_sensors_data_t  next_sensors;
    fccu_flow_snapshot_t next_flow;
    uint32_t             sensors_read_all_calls;
    uint32_t             sensors_read_temp_calls;
    uint32_t             sensors_read_slow_calls;
    uint32_t             sensors_get_flow_calls;

    bool                 storage_has_cfg;
    fccu_persisted_cfg_t stored_cfg;
    int                  storage_save_rc;
    uint32_t             storage_save_calls;
} mock_hal_state_t;

static mock_hal_state_t mock;
static fccu_controller_t ctrl;

static void mock_set_main_valve(uint8_t state) {
    mock.main_valve_state = state;
    mock.set_main_calls++;
}

static void mock_set_purge_valve(uint8_t state) {
    mock.purge_valve_state = state;
    mock.set_purge_calls++;
}

static void mock_schedule_purge_close(uint16_t duration_ms) {
    mock.last_purge_schedule_ms = duration_ms;
    mock.schedule_purge_calls++;
}

static void mock_set_fan_duty(uint8_t duty_percent) {
    mock.fan_duty = duty_percent;
    mock.set_fan_duty_calls++;
}

static void mock_emergency_stop(void) {
    mock.main_valve_state = 0U;
    mock.purge_valve_state = 0U;
    mock.fan_duty = 0U;
    mock.emergency_stop_calls++;
}

static void mock_can_send_state(uint8_t state, uint8_t main_valve, uint8_t purge_valve,
                                uint8_t fan_state, uint8_t fan_duty) {
    mock.can_send_state_calls++;
    mock.last_tx_state       = state;
    mock.last_tx_main_valve  = main_valve;
    mock.last_tx_purge_valve = purge_valve;
    mock.last_tx_fan_state   = fan_state;
    mock.last_tx_fan_duty    = fan_duty;
}

static void mock_can_send_telemetry(const fccu_telemetry_t *tel) {
    mock.can_send_telemetry_calls++;
    if (tel != NULL) {
        mock.last_telemetry = *tel;
    }
}

static bool mock_can_get_mcu_fc_voltage_mv(int32_t *out_mv, uint32_t now_ms) {
    ARG_UNUSED(now_ms);
    if (!mock.mcu_voltage_valid || out_mv == NULL) {
        return false;
    }
    *out_mv = mock.mcu_voltage_mv;
    return true;
}

static void mock_sensors_read_all(fccu_sensors_data_t *out) {
    mock.sensors_read_all_calls++;
    if (out != NULL) {
        *out = mock.next_sensors;
    }
}

static void mock_sensors_read_temp(fccu_sensors_data_t *out) {
    mock.sensors_read_temp_calls++;
    if (out != NULL) {
        out->fc_temp_mv    = mock.next_sensors.fc_temp_mv;
        out->fc_temp_x100  = mock.next_sensors.fc_temp_x100;
        out->fc_temp_valid = mock.next_sensors.fc_temp_valid;
    }
}

static void mock_sensors_read_slow(fccu_sensors_data_t *out) {
    mock.sensors_read_slow_calls++;
    if (out != NULL) {
        out->lp_pressure_mv        = mock.next_sensors.lp_pressure_mv;
        out->hp_pressure_mv        = mock.next_sensors.hp_pressure_mv;
        out->fc_voltage_mv         = mock.next_sensors.fc_voltage_mv;
        out->sc_voltage_mv         = mock.next_sensors.sc_voltage_mv;
        out->fc_current_mv         = mock.next_sensors.fc_current_mv;
        out->ambient_temp_x100     = mock.next_sensors.ambient_temp_x100;
        out->ambient_humidity_x100 = mock.next_sensors.ambient_humidity_x100;
        out->ambient_pressure_x100 = mock.next_sensors.ambient_pressure_x100;
        out->ambient_valid         = mock.next_sensors.ambient_valid;
    }
}

static void mock_sensors_get_flow_snapshot(fccu_flow_snapshot_t *out) {
    mock.sensors_get_flow_calls++;
    if (out != NULL) {
        *out = mock.next_flow;
    }
}

static bool mock_storage_load(fccu_persisted_cfg_t *out) {
    if (!mock.storage_has_cfg || out == NULL) {
        return false;
    }
    *out = mock.stored_cfg;
    return true;
}

static int mock_storage_save(const fccu_persisted_cfg_t *cfg) {
    mock.storage_save_calls++;
    if (mock.storage_save_rc != 0) {
        return mock.storage_save_rc;
    }
    if (cfg != NULL) {
        mock.stored_cfg = *cfg;
        mock.storage_has_cfg = true;
    }
    return 0;
}

static const fccu_controller_hal_t mock_hal = {
        .set_main_valve            = mock_set_main_valve,
        .set_purge_valve           = mock_set_purge_valve,
        .schedule_purge_close      = mock_schedule_purge_close,
        .set_fan_duty              = mock_set_fan_duty,
        .emergency_stop            = mock_emergency_stop,
        .can_send_state            = mock_can_send_state,
        .can_send_telemetry        = mock_can_send_telemetry,
        .can_get_mcu_fc_voltage_mv = mock_can_get_mcu_fc_voltage_mv,
        .sensors_read_all          = mock_sensors_read_all,
        .sensors_read_temp         = mock_sensors_read_temp,
        .sensors_read_slow         = mock_sensors_read_slow,
        .sensors_get_flow_snapshot = mock_sensors_get_flow_snapshot,
        .storage_load              = mock_storage_load,
        .storage_save              = mock_storage_save
};

static void ensure_running(uint32_t t_ms) {
    fccu_controller_start(&ctrl, t_ms);
    if (ctrl.state_ctx.state != STATE_RUNNING) {
        fccu_event_t evt = {
                .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
                .timestamp_ms = t_ms,
                .data.u8_val  = 1U
        };
        fccu_controller_handle_event(&ctrl, &evt);
        fccu_controller_tick(&ctrl, t_ms);
    }
    zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);
}

static void before_each(void *f) {
    ARG_UNUSED(f);
    memset(&mock, 0, sizeof(mock));
    mock.next_sensors.fc_temp_valid = true;
    mock.next_sensors.fc_temp_x100  = 2800; /* 28.00 C */
    mock.next_sensors.ambient_valid = true;
    mock.next_sensors.ambient_temp_x100 = 2500;
    fccu_controller_init(&ctrl, &mock_hal);
}

ZTEST_SUITE(fccu_control_loop_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_control_loop_tests, test_can_failsafe_3000ms_triggers_emergency_stop) {
#if FCCU_ENABLE_CAN_FAILSAFE
ensure_running(1000U);

    /* Otwórz zawór główny i ustaw wentylator na 60% */
    fccu_event_t evt_main = {
            .type         = FCCU_EVT_CAN_MAIN_VALVE,
            .timestamp_ms = 1000U,
            .data.u8_val  = 1U
    };
    fccu_event_t evt_fan = {
            .type             = FCCU_EVT_CAN_FAN_CMD,
            .timestamp_ms     = 1000U,
            .data.fan_cmd.on  = 1U,
            .data.fan_cmd.duty = 60U
    };
    fccu_controller_handle_event(&ctrl, &evt_main);
    fccu_controller_handle_event(&ctrl, &evt_fan);
    zassert_equal(mock.main_valve_state, 1U);
    zassert_equal(mock.fan_duty, 60U);

    /* Po 2999 ms bez ramki CAN -> system nadal pracuje */
    fccu_controller_tick(&ctrl, 1000U + FCCU_CAN_TIMEOUT_MS - 1U);
    zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);
    zassert_equal(mock.main_valve_state, 1U);
    zassert_equal(mock.emergency_stop_calls, 0U);

    /* Ramka podtrzymująca (np. enable=1) przesuwa timeout na 3900 + 3000 ms */
    fccu_event_t evt_keepalive = {
            .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
            .timestamp_ms = 3900U,
            .data.u8_val  = 1U
    };
    fccu_controller_handle_event(&ctrl, &evt_keepalive);
    fccu_controller_tick(&ctrl, 3900U + FCCU_CAN_TIMEOUT_MS - 1U);
    zassert_equal(ctrl.state_ctx.state, STATE_RUNNING);

    /* Dokładnie po 3000 ms od ostatniej ramki -> STOPPED i emergency_stop() */
    fccu_controller_tick(&ctrl, 3900U + FCCU_CAN_TIMEOUT_MS);
    zassert_equal(ctrl.state_ctx.state, STATE_STOPPED);
    zassert_true(mock.emergency_stop_calls > 0U);
    zassert_equal(ctrl.valves_ctx.main_valve, 0U);
    zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
    zassert_equal(ctrl.fan_ctx.duty, 0U);
    zassert_equal(mock.main_valve_state, 0U);
    zassert_equal(mock.fan_duty, 0U);
    zassert_equal(mock.last_tx_state, (uint8_t)STATE_STOPPED);
#endif
}

ZTEST(fccu_control_loop_tests, test_storage_save_error_eio_and_success_roundtrip) {
/* Atrapa Flash zwraca błąd -EIO -> save_settings musi zwrócić -EIO */
mock.storage_save_rc = -EIO;
zassert_equal(fccu_controller_save_settings(&ctrl), -EIO);
zassert_equal(mock.storage_save_calls, 1U);
zassert_false(mock.storage_has_cfg);

/* Konfiguracja wentylatora i purge oraz poprawny zapis */
mock.storage_save_rc = 0;
fccu_fan_set_settings(&ctrl.fan_ctx, FAN_MODE_PID, 12U, 3U, 4U);
fccu_fan_set_manual_duty(&ctrl.fan_ctx, 1U, 75U);
zassert_true(fccu_valves_set_settings(&ctrl.valves_ctx, 25U, 180U, true,
PURGE_MODE_BOTH, 19200U, 7U));

zassert_equal(fccu_controller_save_settings(&ctrl), 0);
zassert_true(mock.storage_has_cfg);
zassert_equal(mock.stored_cfg.fan_mode, FAN_MODE_PID);
zassert_equal(mock.stored_cfg.fan_manual_on, 1U);
zassert_equal(mock.stored_cfg.fan_manual_duty, 75U);
zassert_equal(mock.stored_cfg.fan_p_gain, 12U);
zassert_equal(mock.stored_cfg.fan_i_gain, 3U);
zassert_equal(mock.stored_cfg.fan_d_gain, 4U);
zassert_equal(mock.stored_cfg.purge_mode, PURGE_MODE_BOTH);
zassert_equal(mock.stored_cfg.purge_interval_s, 25U);
zassert_equal(mock.stored_cfg.purge_duration_ms, 180U);
zassert_equal(mock.stored_cfg.purge_voltage_threshold_mv, 19200U);
zassert_equal(mock.stored_cfg.purge_voltage_cooldown_s, 7U);

/* Odtworzenie w świeżej instancji sterownika po restarcie */
fccu_controller_t restored;
fccu_controller_init(&restored, &mock_hal);
zassert_true(fccu_controller_load_settings(&restored));
zassert_equal(restored.fan_ctx.mode, FAN_MODE_PID);
zassert_equal(restored.fan_ctx.manual_state, 1U);
zassert_equal(restored.fan_ctx.manual_duty, 75U);
zassert_equal(restored.fan_ctx.p_gain, 12U);
zassert_equal(restored.fan_ctx.i_gain, 3U);
zassert_equal(restored.fan_ctx.d_gain, 4U);
zassert_equal(restored.valves_ctx.purge_mode, PURGE_MODE_BOTH);
zassert_equal(restored.valves_ctx.purge_interval_s, 25U);
zassert_equal(restored.valves_ctx.purge_duration_ms, 180U);
zassert_equal(restored.valves_ctx.purge_voltage_threshold_mv, 19200U);
zassert_equal(restored.valves_ctx.purge_voltage_cooldown_s, 7U);
}

ZTEST(fccu_control_loop_tests, test_critical_flags_stop_and_purge_done) {
ensure_running(1000U);

/* Otwórz purge zdarzeniem ręcznym */
fccu_event_t evt_purge = {
        .type         = FCCU_EVT_CAN_MANUAL_PURGE,
        .timestamp_ms = 1100U
};
fccu_controller_handle_event(&ctrl, &evt_purge);
zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
zassert_equal(mock.purge_valve_state, 1U);

/* Symulacja utraconego zdarzenia PURGE_TIMEOUT przez flagę atomową */
atomic_t flags = ATOMIC_INIT(0);
atomic_set_bit(&flags, FCCU_CRIT_PURGE_DONE_BIT);
fccu_controller_process_crit_flags(&ctrl, &flags, 1200U);

zassert_equal(atomic_get(&flags), 0);
zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
zassert_equal(mock.purge_valve_state, 0U);
zassert_equal(mock.last_tx_purge_valve, 0U);

/* Symulacja utraconej komendy STOP przez flagę atomową */
atomic_set_bit(&flags, FCCU_CRIT_STOP_BIT);
fccu_controller_process_crit_flags(&ctrl, &flags, 1300U);
fccu_controller_tick(&ctrl, 1300U);

zassert_equal(atomic_get(&flags), 0);
zassert_equal(ctrl.state_ctx.state, STATE_STOPPED);
zassert_true(mock.emergency_stop_calls > 0U);
}

ZTEST(fccu_control_loop_tests, test_ntc_fault_forces_failsafe_100pct_fan_in_loop) {
ensure_running(1000U);

fccu_event_t evt_fan_cfg = {
        .type                     = FCCU_EVT_CAN_FAN_SETTINGS,
        .timestamp_ms             = 1010U,
        .data.fan_settings.mode   = FAN_MODE_LINEAR,
        .data.fan_settings.p_gain = 0U,
        .data.fan_settings.i_gain = 0U,
        .data.fan_settings.d_gain = 0U
};
fccu_controller_handle_event(&ctrl, &evt_fan_cfg);
zassert_equal(ctrl.fan_ctx.duty, 0U);

/* Uszkodzenie NTC w kroku 100 ms, a następnie reakcja regulatora w kroku 50 ms */
mock.next_sensors.fc_temp_valid = false;
mock.next_sensors.ambient_valid = false;
fccu_controller_tick(&ctrl, 1100U);

zassert_equal(ctrl.fan_ctx.state, 1U);
zassert_equal(ctrl.fan_ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
zassert_equal(mock.fan_duty, FCCU_FAN_DUTY_MAX_PCT);

/* Odzyskanie poprawnego pomiaru 28.00 C -> wyłączenie wentylatora */
mock.next_sensors.fc_temp_valid     = true;
mock.next_sensors.fc_temp_x100      = 2800;
mock.next_sensors.ambient_valid     = true;
mock.next_sensors.ambient_temp_x100 = 2800;

fccu_controller_tick(&ctrl, 1200U);
zassert_equal(ctrl.fan_ctx.state, 0U);
zassert_equal(ctrl.fan_ctx.duty, 0U);
zassert_equal(mock.fan_duty, 0U);
}

ZTEST(fccu_control_loop_tests, test_periodic_loop_timings_10_50_100_1000ms) {
mock.next_sensors.lp_pressure_mv = 1500; /* 5.00 bar -> 500 */
mock.next_sensors.hp_pressure_mv = 1500; /* 175.00 bar -> 17500 */
mock.next_sensors.fc_voltage_mv  = 4300; /* 12.10 V -> 1210 */
mock.next_sensors.fc_current_mv  = 2100; /* +10.00 A -> 1000 */
mock.next_flow.effective_period_us = 10000U;
mock.next_flow.total_pulses        = 1000ULL;

ensure_running(1000U);
uint32_t base_state_tx = mock.can_send_state_calls;
uint32_t base_fan_tx   = mock.set_fan_duty_calls;

/* t = 1009 ms: żaden okres jeszcze nie minął */
fccu_controller_tick(&ctrl, 1009U);
zassert_equal(mock.can_send_state_calls, base_state_tx);
zassert_equal(mock.set_fan_duty_calls, base_fan_tx);
zassert_equal(mock.sensors_read_temp_calls, 0U);
zassert_equal(mock.can_send_telemetry_calls, 0U);

/* t = 1010 ms: wysyłka stanu 0x500 (10 ms) */
fccu_controller_tick(&ctrl, 1010U);
zassert_equal(mock.can_send_state_calls, base_state_tx + 1U);
zassert_equal(mock.set_fan_duty_calls, base_fan_tx);

/* t = 1050 ms: krok wentylatora (50 ms) */
fccu_controller_tick(&ctrl, 1050U);
zassert_equal(mock.set_fan_duty_calls, base_fan_tx + 1U);
zassert_equal(mock.sensors_read_temp_calls, 0U);

/* t = 1100 ms: pomiar temperatury NTC (100 ms) */
fccu_controller_tick(&ctrl, 1100U);
zassert_equal(mock.sensors_read_temp_calls, 1U);
zassert_equal(mock.can_send_telemetry_calls, 0U);

/* t = 2000 ms: wolne czujniki, przepływ i telemetria (1000 ms) */
fccu_controller_tick(&ctrl, 2000U);
zassert_equal(mock.sensors_read_slow_calls, 1U);
zassert_equal(mock.sensors_get_flow_calls, 1U);
zassert_equal(mock.can_send_telemetry_calls, 1U);
zassert_equal(mock.last_telemetry.total_volume_x1000, 1000U);
zassert_equal(mock.last_telemetry.lp_pressure_x100, 500U);
zassert_equal(mock.last_telemetry.hp_pressure_x100, 17500U);
zassert_equal(mock.last_telemetry.fc_voltage_x100, 1210);
zassert_equal(mock.last_telemetry.fc_current_x100, 1000);
}

ZTEST(fccu_control_loop_tests, test_button_and_auto_purge_voltage) {
ensure_running(1000U);

/* Single click otwiera zawór główny i synchronizuje timer purge */
fccu_event_t evt_single = {
        .type         = FCCU_EVT_BTN_SINGLE_CLICK,
        .timestamp_ms = 1100U
};
fccu_controller_handle_event(&ctrl, &evt_single);
zassert_equal(ctrl.valves_ctx.main_valve, 1U);
zassert_equal(mock.main_valve_state, 1U);
zassert_equal(ctrl.valves_ctx.last_purge_time_ms, 1100U);

/* Double click wyzwala purge i planuje jego zamknięcie */
fccu_event_t evt_double = {
        .type         = FCCU_EVT_BTN_DOUBLE_CLICK,
        .timestamp_ms = 1200U
};
fccu_controller_handle_event(&ctrl, &evt_double);
zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
zassert_equal(mock.purge_valve_state, 1U);
zassert_equal(mock.schedule_purge_calls, 1U);
zassert_equal(mock.last_purge_schedule_ms, FCCU_PURGE_DURATION_DEFAULT_MS);

/* Zdarzenie PURGE_TIMEOUT zamyka zawór */
fccu_event_t evt_timeout = {
        .type         = FCCU_EVT_PURGE_TIMEOUT,
        .timestamp_ms = 1300U
};
fccu_controller_handle_event(&ctrl, &evt_timeout);
zassert_equal(ctrl.valves_ctx.purge_valve, 0U);
zassert_equal(mock.purge_valve_state, 0U);

/* Konfiguracja auto-purge napięciowego (próg 20000 mV, cooldown 1 s) */
fccu_event_t evt_vcfg = {
        .type                                     = FCCU_EVT_CAN_VALVE_SETTINGS,
        .timestamp_ms                             = 1400U,
        .data.valve_settings.interval_s           = 0U,
        .data.valve_settings.duration_ms          = 150U,
        .data.valve_settings.has_voltage_cfg      = 1U,
        .data.valve_settings.mode                 = PURGE_MODE_VOLTAGE,
        .data.valve_settings.voltage_threshold_mv = 20000U,
        .data.valve_settings.voltage_cooldown_s   = 1U
};
fccu_controller_handle_event(&ctrl, &evt_vcfg);

mock.mcu_voltage_valid = true;
mock.mcu_voltage_mv    = 19000;

/* Po 1000 ms od ostatniego purge (1200 -> 2200) -> automatyczne wyzwolenie */
fccu_controller_tick(&ctrl, 2200U);
zassert_equal(ctrl.valves_ctx.purge_valve, 1U);
zassert_equal(mock.purge_valve_state, 1U);
zassert_equal(mock.last_purge_schedule_ms, 150U);
}

ZTEST(fccu_control_loop_tests, test_null_pointer_safety) {
atomic_t flags = ATOMIC_INIT(0);
fccu_event_t evt = { .type = FCCU_EVT_PURGE_TIMEOUT };

fccu_controller_init(NULL, &mock_hal);
zassert_false(fccu_controller_load_settings(NULL));
zassert_equal(fccu_controller_save_settings(NULL), -ENODEV);
fccu_controller_start(NULL, 0U);
fccu_controller_handle_event(NULL, &evt);
fccu_controller_handle_event(&ctrl, NULL);
fccu_controller_process_crit_flags(NULL, &flags, 0U);
fccu_controller_process_crit_flags(&ctrl, NULL, 0U);
fccu_controller_tick(NULL, 0U);
}