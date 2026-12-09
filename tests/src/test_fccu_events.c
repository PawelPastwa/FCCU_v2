#include <errno.h>
#include <zephyr/ztest.h>
#include "fccu_events.h"

/* Wspólne definicje kolejki i flag krytycznych dla wszystkich testów ztest */
K_MSGQ_DEFINE(fccu_event_q, sizeof(fccu_event_t), 16, 4);
atomic_t fccu_crit_flags = ATOMIC_INIT(0);

static void fill_event_queue(void) {
    fccu_event_t filler = {
            .type         = FCCU_EVT_CAN_MAIN_VALVE,
            .timestamp_ms = 100U,
            .data.u8_val  = 1U
    };

    for (uint32_t i = 0U; i < 16U; i++) {
        filler.timestamp_ms = 100U + i;
        zassert_equal(fccu_event_post(&filler), 0);
    }
    zassert_equal(k_msgq_num_used_get(&fccu_event_q), 16U);
    zassert_equal(atomic_get(&fccu_crit_flags), 0);
}

static void before_each(void *f) {
    ARG_UNUSED(f);
    k_msgq_purge(&fccu_event_q);
    (void)atomic_set(&fccu_crit_flags, 0);
}

ZTEST_SUITE(fccu_events_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_events_tests, test_null_event_rejected) {
zassert_equal(fccu_event_post(NULL), -EINVAL);
zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);
zassert_equal(atomic_get(&fccu_crit_flags), 0);
}

ZTEST(fccu_events_tests, test_normal_post_fifo_and_no_crit_flags) {
fccu_event_t evt_stop = {
        .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
        .timestamp_ms = 1234U,
        .data.u8_val  = 0U
};
fccu_event_t evt_purge = {
        .type         = FCCU_EVT_PURGE_TIMEOUT,
        .timestamp_ms = 1334U
};

zassert_equal(fccu_event_post(&evt_stop), 0);
zassert_equal(fccu_event_post(&evt_purge), 0);
zassert_equal(k_msgq_num_used_get(&fccu_event_q), 2U);
zassert_equal(atomic_get(&fccu_crit_flags), 0);

fccu_event_t rx;
zassert_equal(k_msgq_get(&fccu_event_q, &rx, K_NO_WAIT), 0);
zassert_equal(rx.type, FCCU_EVT_CAN_SYSTEM_ENABLE);
zassert_equal(rx.timestamp_ms, 1234U);
zassert_equal(rx.data.u8_val, 0U);

zassert_equal(k_msgq_get(&fccu_event_q, &rx, K_NO_WAIT), 0);
zassert_equal(rx.type, FCCU_EVT_PURGE_TIMEOUT);
zassert_equal(rx.timestamp_ms, 1334U);
zassert_equal(k_msgq_num_used_get(&fccu_event_q), 0U);
}

ZTEST(fccu_events_tests, test_overflow_sets_stop_critical_flag) {
fill_event_queue();

fccu_event_t evt_stop = {
        .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
        .timestamp_ms = 5000U,
        .data.u8_val  = 0U
};

zassert_not_equal(fccu_event_post(&evt_stop), 0);
zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
}

ZTEST(fccu_events_tests, test_overflow_sets_purge_done_critical_flag) {
fill_event_queue();

fccu_event_t evt_purge_done = {
        .type         = FCCU_EVT_PURGE_TIMEOUT,
        .timestamp_ms = 6000U
};

zassert_not_equal(fccu_event_post(&evt_purge_done), 0);
zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
}

ZTEST(fccu_events_tests, test_overflow_non_critical_events_do_not_set_flags) {
fill_event_queue();

/* START (u8_val == 1U) przy przepełnieniu nie może ustawiać flagi STOP */
fccu_event_t evt_start = {
        .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
        .timestamp_ms = 7000U,
        .data.u8_val  = 1U
};
fccu_event_t evt_btn = {
        .type         = FCCU_EVT_BTN_SINGLE_CLICK,
        .timestamp_ms = 7001U
};
fccu_event_t evt_fan = {
        .type         = FCCU_EVT_CAN_FAN_CMD,
        .timestamp_ms = 7002U
};

zassert_not_equal(fccu_event_post(&evt_start), 0);
zassert_not_equal(fccu_event_post(&evt_btn), 0);
zassert_not_equal(fccu_event_post(&evt_fan), 0);
zassert_equal(atomic_get(&fccu_crit_flags), 0);
}

ZTEST(fccu_events_tests, test_overflow_both_critical_flags_independent) {
fill_event_queue();

fccu_event_t evt_stop = {
        .type         = FCCU_EVT_CAN_SYSTEM_ENABLE,
        .timestamp_ms = 8000U,
        .data.u8_val  = 0U
};
fccu_event_t evt_purge_done = {
        .type         = FCCU_EVT_PURGE_TIMEOUT,
        .timestamp_ms = 8001U
};

zassert_not_equal(fccu_event_post(&evt_stop), 0);
zassert_not_equal(fccu_event_post(&evt_purge_done), 0);

zassert_true(atomic_test_and_clear_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
zassert_false(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_STOP_BIT));
zassert_true(atomic_test_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));

zassert_true(atomic_test_and_clear_bit(&fccu_crit_flags, FCCU_CRIT_PURGE_DONE_BIT));
zassert_equal(atomic_get(&fccu_crit_flags), 0);
}