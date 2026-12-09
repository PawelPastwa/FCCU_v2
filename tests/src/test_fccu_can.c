#include <errno.h>
#include <string.h>
#include <zephyr/ztest.h>
#include <zephyr/device.h>
#include <zephyr/drivers/can.h>

#include "candef.h"
#include "fccu_config.h"
#include "fccu_events.h"
#include "bsp/system_status.h"
#include "comm/fccu_can.h"

#define MOCK_MAX_FILTERS 16U
#define MOCK_MAX_TX      16U

typedef struct {
    struct can_filter filter;
    can_rx_callback_t callback;
    void             *user_data;
} mock_rx_filter_t;

typedef struct {
    struct can_frame frame;
    k_timeout_t      timeout;
    bool             has_cb;
} mock_tx_record_t;

typedef struct {
    mock_rx_filter_t filters[MOCK_MAX_FILTERS];
    size_t           filter_count;

    mock_tx_record_t tx[MOCK_MAX_TX];
    size_t           tx_count;

    bool           started;
    enum can_state bus_state;
    uint32_t       recover_calls;

    int  add_filter_rc;
    int  start_rc;
    int  send_rc;
    int  send_cb_err;
    bool invoke_tx_cb;
} mock_can_state_t;

static mock_can_state_t mock_can;
static can_status       mock_sys_status = STATUS_CAN_ERROR;

/* Atrapa modułu system_status.c (bez GPIO i wątku LED) */
void init_system_status(void) {
    mock_sys_status = STATUS_CAN_ERROR;
}

void set_system_status(can_status new_status) {
    mock_sys_status = new_status;
}

can_status get_system_status(void) {
    return mock_sys_status;
}

static int mock_can_start(const struct device *dev) {
    ARG_UNUSED(dev);
    if (mock_can.start_rc != 0) {
        return mock_can.start_rc;
    }
    mock_can.started = true;
    return 0;
}

static int mock_can_add_rx_filter(const struct device *dev,
                                  can_rx_callback_t callback,
                                  void *user_data,
                                  const struct can_filter *filter) {
    ARG_UNUSED(dev);
    if (mock_can.add_filter_rc < 0) {
        return mock_can.add_filter_rc;
    }
    if (mock_can.filter_count >= MOCK_MAX_FILTERS) {
        return -ENOSPC;
    }

    size_t idx = mock_can.filter_count++;
    mock_can.filters[idx].filter    = *filter;
    mock_can.filters[idx].callback  = callback;
    mock_can.filters[idx].user_data = user_data;
    return (int)idx;
}

static int mock_can_send(const struct device *dev,
                         const struct can_frame *frame,
                         k_timeout_t timeout,
                         can_tx_callback_t callback,
                         void *user_data) {
    if (mock_can.tx_count < MOCK_MAX_TX) {
        mock_can.tx[mock_can.tx_count].frame   = *frame;
        mock_can.tx[mock_can.tx_count].timeout = timeout;
        mock_can.tx[mock_can.tx_count].has_cb  = (callback != NULL);
        mock_can.tx_count++;
    }

    if (mock_can.send_rc != 0) {
        return mock_can.send_rc;
    }

    if (callback != NULL && mock_can.invoke_tx_cb) {
        callback(dev, mock_can.send_cb_err, user_data);
    }

    return 0;
}

static int mock_can_get_state(const struct device *dev,
                              enum can_state *state,
                              struct can_bus_err_cnt *err_cnt) {
    ARG_UNUSED(dev);
    if (state != NULL) {
        *state = mock_can.bus_state;
    }
    if (err_cnt != NULL) {
        err_cnt->tx_err_cnt = 0U;
        err_cnt->rx_err_cnt = 0U;
    }
    return 0;
}

#ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
static int mock_can_recover(const struct device *dev, k_timeout_t timeout) {
    ARG_UNUSED(dev);
    ARG_UNUSED(timeout);
    mock_can.recover_calls++;
    return 0;
}
#endif

static DEVICE_API(can, mock_can_api) = {
        .start         = mock_can_start,
        .send          = mock_can_send,
        .add_rx_filter = mock_can_add_rx_filter,
        .get_state     = mock_can_get_state,
#ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
        .recover       = mock_can_recover,
#endif
};

static struct device_state mock_can_dev_state_ready = {
        .init_res    = 0,
        .initialized = true,
};

static struct device_state mock_can_dev_state_unready = {
        .init_res    = -ENODEV,
        .initialized = false,
};

static const struct device mock_can_dev = {
        .name  = "mock_can",
        .api   = &mock_can_api,
        .state = &mock_can_dev_state_ready,
};

static const struct device mock_can_dev_unready = {
        .name  = "mock_can_unready",
        .api   = &mock_can_api,
        .state = &mock_can_dev_state_unready,
};

static size_t inject_rx_frame(const struct can_frame *frame) {
    size_t matched = 0U;
    for (size_t i = 0U; i < mock_can.filter_count; i++) {
        const struct can_filter *f = &mock_can.filters[i].filter;
        bool filter_ide = (f->flags & CAN_FILTER_IDE) != 0U;
        bool frame_ide  = (frame->flags & CAN_FRAME_IDE) != 0U;

        if (filter_ide == frame_ide && ((frame->id & f->mask) == (f->id & f->mask))) {
            struct can_frame copy = *frame;
            mock_can.filters[i].callback(&mock_can_dev, &copy, mock_can.filters[i].user_data);
            matched++;
        }
    }
    return matched;
}

static const mock_tx_record_t *find_tx_by_id(uint32_t frame_id) {
    for (size_t i = 0U; i < mock_can.tx_count; i++) {
        if (mock_can.tx[i].frame.id == frame_id) {
            return &mock_can.tx[i];
        }
    }
    return NULL;
}

static void before_each(void *f) {
    ARG_UNUSED(f);
    memset(&mock_can, 0, sizeof(mock_can));
    mock_can.bus_state    = CAN_STATE_ERROR_ACTIVE;
    mock_can.invoke_tx_cb = true;

    mock_sys_status = STATUS_CAN_ERROR;
    k_msgq_purge(&fccu_event_q);
    (void)atomic_set(&fccu_crit_flags, 0);

    fccu_can_reset_for_test();
    fccu_can_set_device_for_test(&mock_can_dev);
}

ZTEST_SUITE(fccu_can_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_can_tests, test_init_registers_filters_and_handles_errors) {
/* Nieprzygotowane urządzenie -> -ENODEV */
fccu_can_set_device_for_test(&mock_can_dev_unready);
zassert_equal(fccu_can_init(), -ENODEV);

/* Błąd dodania filtra RX */
fccu_can_set_device_for_test(&mock_can_dev);
mock_can.add_filter_rc = -ENOSPC;
zassert_equal(fccu_can_init(), -ENOSPC);
zassert_false(mock_can.started);

/* Błąd startu kontrolera CAN */
mock_can.add_filter_rc = 0;
mock_can.filter_count  = 0U;
mock_can.start_rc      = -EIO;
zassert_equal(fccu_can_init(), -EIO);
zassert_false(mock_can.started);

/* Poprawna inicjalizacja: 7 rozszerzonych filtrów 29-bit + start */
mock_can.start_rc     = 0;
mock_can.filter_count = 0U;
zassert_equal(fccu_can_init(), 0);
zassert_true(mock_can.started);
zassert_equal(mock_can.filter_count, 7U);

for (size_t i = 0U; i < mock_can.filter_count; i++) {
zassert_true((mock_can.filters[i].filter.flags & CAN_FILTER_IDE) != 0U);
zassert_equal(mock_can.filters[i].filter.mask, CAN_EXT_ID_MASK);
zassert_not_null(mock_can.filters[i].callback);
}
}

ZTEST(fccu_can_tests, test_send_state_0x500_and_flow_fast_0x507) {
fccu_can_send_state((uint8_t)STATE_RUNNING, 1U, 1U, 1U, 65U);
zassert_equal(mock_can.tx_count, 1U);

const mock_tx_record_t *st_rec = &mock_can.tx[0];
zassert_equal(st_rec->frame.id, CANDEF_FCCU_STATE_FRAME_ID);
zassert_equal(st_rec->frame.dlc, CANDEF_FCCU_STATE_LENGTH);
zassert_true((st_rec->frame.flags & CAN_FRAME_IDE) != 0U);
zassert_true(K_TIMEOUT_EQ(st_rec->timeout, K_NO_WAIT));

struct candef_fccu_state_t unpacked_state;
zassert_equal(candef_fccu_state_unpack(&unpacked_state, st_rec->frame.data, st_rec->frame.dlc), 0);
zassert_equal(unpacked_state.state, (uint8_t)STATE_RUNNING);
zassert_equal(unpacked_state.main_valve, 1U);
zassert_equal(unpacked_state.purge_valve, 1U);
zassert_equal(unpacked_state.fan_state, 1U);
zassert_equal(unpacked_state.fan_duty, 65U);

/* Ramka 0x507 (szybki przepływ 12.345 Ln/min -> 12345 = 0x00003039) */
fccu_can_send_flow_fast(12345U);
zassert_equal(mock_can.tx_count, 2U);

const mock_tx_record_t *fl_rec = &mock_can.tx[1];
zassert_equal(fl_rec->frame.id, CANDEF_FCCU_HYDROGEN_FLOW_FRAME_ID);
zassert_equal(fl_rec->frame.dlc, CANDEF_FCCU_HYDROGEN_FLOW_LENGTH);
zassert_true((fl_rec->frame.flags & CAN_FRAME_IDE) != 0U);
zassert_true(K_TIMEOUT_EQ(fl_rec->timeout, K_NO_WAIT));
zassert_equal(fl_rec->frame.data[0], 0x39U);
zassert_equal(fl_rec->frame.data[1], 0x30U);
zassert_equal(fl_rec->frame.data[2], 0x00U);
zassert_equal(fl_rec->frame.data[3], 0x00U);

/* Gdy urządzenie nie jest gotowe -> brak wysyłki */
fccu_can_set_device_for_test(&mock_can_dev_unready);
fccu_can_send_state((uint8_t)STATE_STOPPED, 0U, 0U, 0U, 0U);
fccu_can_send_flow_fast(999U);
zassert_equal(mock_can.tx_count, 2U);
}

ZTEST(fccu_can_tests, test_send_telemetry_0x506_scale_0001_and_no_dup_0x500) {
fccu_telemetry_t tel = {
        .state                 = STATE_RUNNING,
        .main_valve            = 1U,
        .purge_valve           = 0U,
        .fan_state             = 1U,
        .fan_duty              = 50U,
        .total_volume_x1000    = 1000U, /* 1.000 Ln -> 0x000003E8 -> E8 03 00 00 */
        .lp_pressure_x100      = 525U,
        .hp_pressure_x100      = 17500U,
        .fc_voltage_x100       = 2410,
        .fc_current_x100       = 1050,
        .fc_temp_x100          = 4125,
        .ambient_temp_x100     = 2350,
        .ambient_humidity_x100 = 4800U,
        .ambient_pressure_x100 = 1013U
};

/* Pierwsza wysyłka przed potwierdzeniem poprzedniego ACK -> ustawia ACK, status jeszcze ERROR */
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_ERROR);

/* Brak duplikatu ramki 0x500 w fccu_can_send_telemetry() */
zassert_is_null(find_tx_by_id(CANDEF_FCCU_STATE_FRAME_ID));

/* Ramka 0x506: skala 0.001 Ln -> total_volume_x1000 = 1000 daje bajty E8 03 00 00 */
const mock_tx_record_t *h2_tot = find_tx_by_id(CANDEF_FCCU_HYDROGEN_TOTAL_FRAME_ID);
zassert_not_null(h2_tot);
zassert_equal(h2_tot->frame.dlc, 4U);
zassert_true((h2_tot->frame.flags & CAN_FRAME_IDE) != 0U);
zassert_equal(h2_tot->frame.data[0], 0xE8U);
zassert_equal(h2_tot->frame.data[1], 0x03U);
zassert_equal(h2_tot->frame.data[2], 0x00U);
zassert_equal(h2_tot->frame.data[3], 0x00U);

/* Ramka 0x502: LP i HP pressure */
const mock_tx_record_t *h2_p = find_tx_by_id(CANDEF_FCCU_HYDROGEN_FRAME_ID);
zassert_not_null(h2_p);
struct candef_fccu_hydrogen_t h2_unpacked;
zassert_equal(candef_fccu_hydrogen_unpack(&h2_unpacked, h2_p->frame.data, h2_p->frame.dlc), 0);
zassert_equal(h2_unpacked.h2_lp_pressure, 525U);
zassert_equal(h2_unpacked.h2_hp_pressure, 17500U);
zassert_equal(h2_unpacked.leakage_voltage, 0);

#if FCCU_USE_EXTRA_SENSORS
const mock_tx_record_t *pwr = find_tx_by_id(CANDEF_FCCU_POWER_FRAME_ID);
    zassert_not_null(pwr);
    struct candef_fccu_power_t pwr_unpacked;
    zassert_equal(candef_fccu_power_unpack(&pwr_unpacked, pwr->frame.data, pwr->frame.dlc), 0);
    zassert_equal(pwr_unpacked.fc_voltage, 2410);
    zassert_equal(pwr_unpacked.fc_current, 1050);
#endif

#if FCCU_USE_BME280 || FCCU_USE_FC_TEMP
const mock_tx_record_t *env = find_tx_by_id(CANDEF_FCCU_ENVIRONMENT_FRAME_ID);
    zassert_not_null(env);
    struct candef_fccu_environment_t env_unpacked;
    zassert_equal(candef_fccu_environment_unpack(&env_unpacked, env->frame.data, env->frame.dlc), 0);
    zassert_equal(env_unpacked.fc_temp_c, 4125);
    zassert_equal(env_unpacked.ambient_temp_c, 2350);
    zassert_equal(env_unpacked.ambient_humidity, 4800U);
    zassert_equal(env_unpacked.ambient_pressure, 1013U);
#endif

/* Druga wysyłka po otrzymanym ACK -> STATUS_CAN_OK */
mock_can.tx_count = 0U;
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_OK);

/* Błąd TX -> STATUS_CAN_ERROR */
mock_can.send_rc = -EAGAIN;
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_ERROR);

/* Ochrona przed NULL */
mock_can.tx_count = 0U;
fccu_can_send_telemetry(NULL);
zassert_equal(mock_can.tx_count, 0U);
}

ZTEST(fccu_can_tests, test_send_telemetry_bus_off_stopped_and_unready) {
fccu_telemetry_t tel = { .total_volume_x1000 = 100U };

/* BUS_OFF -> STATUS_CAN_ERROR + próba recovery, brak nadawania ramek */
set_system_status(STATUS_CAN_OK);
mock_can.bus_state = CAN_STATE_BUS_OFF;
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_ERROR);
zassert_equal(mock_can.tx_count, 0U);
#ifdef CONFIG_CAN_MANUAL_RECOVERY_MODE
zassert_equal(mock_can.recover_calls, 1U);
#endif

/* CAN_STATE_STOPPED -> STATUS_CAN_ERROR, brak nadawania */
set_system_status(STATUS_CAN_OK);
mock_can.bus_state = CAN_STATE_STOPPED;
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_ERROR);
zassert_equal(mock_can.tx_count, 0U);

/* Nieprzygotowane urządzenie -> STATUS_CAN_ERROR */
set_system_status(STATUS_CAN_OK);
fccu_can_set_device_for_test(&mock_can_dev_unready);
fccu_can_send_telemetry(&tel);
zassert_equal(get_system_status(), STATUS_CAN_ERROR);
}

ZTEST(fccu_can_tests, test_rx_command_frames_decoded_to_event_queue) {
zassert_equal(fccu_can_init(), 0);

struct can_frame rx;
fccu_event_t evt;

/* 1. 0x510 FCCU_SYSTEM_ENABLE = 1 */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_SYSTEM_ENABLE_FRAME_ID;
rx.dlc   = CANDEF_FCCU_SYSTEM_ENABLE_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_system_enable_t en_msg = { .cmd_system_enable = 1U };
zassert_true(candef_fccu_system_enable_pack(rx.data, &en_msg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_SYSTEM_ENABLE);
zassert_equal(evt.data.u8_val, 1U);

/* 2. 0x511 FCCU_MAIN_VALVE_COMMAND = 1 */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_MAIN_VALVE_COMMAND_FRAME_ID;
rx.dlc   = CANDEF_FCCU_MAIN_VALVE_COMMAND_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_main_valve_command_t mv_msg = { .cmd_main_valve = 1U };
zassert_true(candef_fccu_main_valve_command_pack(rx.data, &mv_msg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_MAIN_VALVE);
zassert_equal(evt.data.u8_val, 1U);

/* 3. 0x512 FCCU_MANUAL_PURGE: wartość 0 ignorowana, TRIGGER_PURGE trafia do kolejki */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_MANUAL_PURGE_FRAME_ID;
rx.dlc   = CANDEF_FCCU_MANUAL_PURGE_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_manual_purge_t mp_msg = { .cmd_manual_purge = 0U };
zassert_true(candef_fccu_manual_purge_pack(rx.data, &mp_msg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);

mp_msg.cmd_manual_purge = CANDEF_FCCU_MANUAL_PURGE_CMD_MANUAL_PURGE_TRIGGER_PURGE_CHOICE;
zassert_true(candef_fccu_manual_purge_pack(rx.data, &mp_msg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_MANUAL_PURGE);

/* 4. 0x513 FCCU_FAN (2 bajty) */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_FAN_FRAME_ID;
rx.dlc   = CANDEF_FCCU_FAN_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_fan_t fan_msg = { .cmd_fan_on = 1U, .cmd_fan_duty = 73U };
zassert_true(candef_fccu_fan_pack(rx.data, &fan_msg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
zassert_equal(evt.data.fan_cmd.on, 1U);
zassert_equal(evt.data.fan_cmd.duty, 73U);

/* 5. 0x520 FCCU_FAN_SETTINGS */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_FAN_SETTINGS_FRAME_ID;
rx.dlc   = CANDEF_FCCU_FAN_SETTINGS_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_fan_settings_t fcfg = {
        .fan_mode = 2U,
        .p_gain   = 15U,
        .i_gain   = 4U,
        .d_gain   = 7U
};
zassert_true(candef_fccu_fan_settings_pack(rx.data, &fcfg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_FAN_SETTINGS);
zassert_equal(evt.data.fan_settings.mode, 2U);
zassert_equal(evt.data.fan_settings.p_gain, 15U);
zassert_equal(evt.data.fan_settings.i_gain, 4U);
zassert_equal(evt.data.fan_settings.d_gain, 7U);

/* 6. 0x521 FCCU_VALVE_SETTINGS (8 bajtów; ujemny interwał -> 0) */
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID;
rx.dlc   = CANDEF_FCCU_VALVE_SETTINGS_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_fccu_valve_settings_t vcfg = {
        .purge_interval_s           = -1,
        .purge_duration_ms          = 220U,
        .purge_mode                 = 2U,
        .purge_voltage_threshold_mv = 19500U,
        .purge_voltage_cooldown_s   = 6U
};
zassert_true(candef_fccu_valve_settings_pack(rx.data, &vcfg, sizeof(rx.data)) > 0);
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_VALVE_SETTINGS);
zassert_equal(evt.data.valve_settings.interval_s, 0U);
zassert_equal(evt.data.valve_settings.duration_ms, 220U);
zassert_equal(evt.data.valve_settings.has_voltage_cfg, 1U);
zassert_equal(evt.data.valve_settings.mode, 2U);
zassert_equal(evt.data.valve_settings.voltage_threshold_mv, 19500U);
zassert_equal(evt.data.valve_settings.voltage_cooldown_s, 6U);
}

ZTEST(fccu_can_tests, test_rx_legacy_frames_0x513_and_0x521) {
zassert_equal(fccu_can_init(), 0);

struct can_frame rx;
fccu_event_t evt;

/* Stara 1-bajtowa ramka 0x513 ON -> duty=100% */
memset(&rx, 0, sizeof(rx));
rx.id      = CANDEF_FCCU_FAN_FRAME_ID;
rx.dlc     = 1U;
rx.flags   = CAN_FRAME_IDE;
rx.data[0] = 1U;
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
zassert_equal(evt.data.fan_cmd.on, 1U);
zassert_equal(evt.data.fan_cmd.duty, FCCU_FAN_DUTY_MAX_PCT);

/* Stara 1-bajtowa ramka 0x513 OFF -> duty=0% */
rx.data[0] = 0U;
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_FAN_CMD);
zassert_equal(evt.data.fan_cmd.on, 0U);
zassert_equal(evt.data.fan_cmd.duty, FCCU_FAN_DUTY_MIN_PCT);

/* Stara 4-bajtowa ramka 0x521 (interval=30 s, duration=150 ms, has_voltage_cfg=0) */
memset(&rx, 0, sizeof(rx));
rx.id      = CANDEF_FCCU_VALVE_SETTINGS_FRAME_ID;
rx.dlc     = 4U;
rx.flags   = CAN_FRAME_IDE;
rx.data[0] = 30U;
rx.data[1] = 0U;
rx.data[2] = 150U;
rx.data[3] = 0U;
zassert_equal(inject_rx_frame(&rx), 1U);
zassert_equal(k_msgq_get(&fccu_event_q, &evt, K_NO_WAIT), 0);
zassert_equal(evt.type, FCCU_EVT_CAN_VALVE_SETTINGS);
zassert_equal(evt.data.valve_settings.interval_s, 30U);
zassert_equal(evt.data.valve_settings.duration_ms, 150U);
zassert_equal(evt.data.valve_settings.has_voltage_cfg, 0U);
}

ZTEST(fccu_can_tests, test_rx_mcu_voltage_0x104_scale_x2_and_timeout) {
zassert_equal(fccu_can_init(), 0);

int32_t mv = 0;

/* Przed pierwszą ramką 0x104 i dla NULL -> false */
zassert_false(fccu_can_get_mcu_fc_voltage_mv(NULL, 1000U));
zassert_false(fccu_can_get_mcu_fc_voltage_mv(&mv, 1000U));

/* Ramka 0x104: raw = 10225 (skala 0.002 V) -> 20450 mV */
struct can_frame rx;
memset(&rx, 0, sizeof(rx));
rx.id    = CANDEF_MCU_ANALOG_FUEL_CELL_FRAME_ID;
rx.dlc   = CANDEF_MCU_ANALOG_FUEL_CELL_LENGTH;
rx.flags = CAN_FRAME_IDE;
struct candef_mcu_analog_fuel_cell_t mcu_msg = {
        .fuel_cell_output_voltage = 10225
};
zassert_true(candef_mcu_analog_fuel_cell_pack(rx.data, &mcu_msg, sizeof(rx.data)) > 0);

uint32_t t_before = k_uptime_get_32();
zassert_equal(inject_rx_frame(&rx), 1U);
uint32_t t_after = k_uptime_get_32();

/* Pomiar ważny w oknie FCCU_MCU_VOLTAGE_TIMEOUT_MS */
zassert_true(fccu_can_get_mcu_fc_voltage_mv(&mv, t_before + FCCU_MCU_VOLTAGE_TIMEOUT_MS));
zassert_equal(mv, 20450);

/* Po przekroczeniu timeoutu -> false */
zassert_false(fccu_can_get_mcu_fc_voltage_mv(&mv, t_after + FCCU_MCU_VOLTAGE_TIMEOUT_MS + 1U));
}