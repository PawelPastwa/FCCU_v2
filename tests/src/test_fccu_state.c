#include <zephyr/ztest.h>
#include "fccu_state.h"
#include "fccu_config.h"

static fccu_state_ctx_t ctx;

static void before_each(void *f) {
    ARG_UNUSED(f);
    fccu_state_init(&ctx);
}

ZTEST_SUITE(fccu_state_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_state_tests, test_init_and_auto_start_behavior) {
zassert_equal(ctx.state, STATE_INIT);
zassert_equal(ctx.last_can_rx_ms, 0U);

fccu_state_t next = fccu_state_step(&ctx, 500U);
#if FCCU_AUTO_START_FROM_INIT
zassert_equal(next, STATE_RUNNING);
    zassert_equal(ctx.state, STATE_RUNNING);
    zassert_equal(ctx.last_can_rx_ms, 500U);
#else
zassert_equal(next, STATE_INIT);
zassert_equal(ctx.state, STATE_INIT);
#endif
}

ZTEST(fccu_state_tests, test_transitions_and_restart) {
zassert_equal(ctx.state, STATE_INIT);

fccu_state_set_enable(&ctx, 1U, 1000U);
zassert_equal(ctx.state, STATE_STARTING);
zassert_equal(ctx.last_can_rx_ms, 1000U);

zassert_equal(fccu_state_step(&ctx, 1500U), STATE_RUNNING);
zassert_equal(ctx.last_can_rx_ms, 1500U);

fccu_state_set_enable(&ctx, 0U, 2000U);
zassert_equal(ctx.state, STATE_STOPPED);
zassert_equal(ctx.last_can_rx_ms, 2000U);

/* W stanie STOPPED krok maszyny nie może samoczynnie uruchomić systemu */
zassert_equal(fccu_state_step(&ctx, 2200U), STATE_STOPPED);

/* Ponowne uruchomienie ze stanu STOPPED */
fccu_state_set_enable(&ctx, 1U, 2500U);
zassert_equal(ctx.state, STATE_STARTING);
zassert_equal(fccu_state_step(&ctx, 2600U), STATE_RUNNING);
zassert_equal(ctx.last_can_rx_ms, 2600U);
}

ZTEST(fccu_state_tests, test_enable_edge_cases_and_invalid_cmd) {
/* Niepoprawna komenda (> 1) w INIT nie zmienia stanu, ale odświeża czas RX */
fccu_state_set_enable(&ctx, 2U, 1000U);
zassert_equal(ctx.state, STATE_INIT);
zassert_equal(ctx.last_can_rx_ms, 1000U);

/* Przejście do RUNNING */
fccu_state_set_enable(&ctx, 1U, 1200U);
zassert_equal(fccu_state_step(&ctx, 1500U), STATE_RUNNING);

/* Ponowne enable=1 w RUNNING utrzymuje RUNNING i odświeża watchdog CAN */
fccu_state_set_enable(&ctx, 1U, 2000U);
zassert_equal(ctx.state, STATE_RUNNING);
zassert_equal(ctx.last_can_rx_ms, 2000U);

/* Niepoprawna komenda w RUNNING nie zatrzymuje układu */
fccu_state_set_enable(&ctx, 99U, 2500U);
zassert_equal(ctx.state, STATE_RUNNING);
zassert_equal(ctx.last_can_rx_ms, 2500U);

/* Ponowne enable=0 w STOPPED utrzymuje STOPPED */
fccu_state_set_enable(&ctx, 0U, 3000U);
zassert_equal(ctx.state, STATE_STOPPED);
fccu_state_set_enable(&ctx, 0U, 3100U);
zassert_equal(ctx.state, STATE_STOPPED);
zassert_equal(ctx.last_can_rx_ms, 3100U);
}

ZTEST(fccu_state_tests, test_failsafe_can_timeout) {
fccu_state_set_enable(&ctx, 1U, 1000U);
fccu_state_step(&ctx, 1000U);

/* Tuż przed timeoutem -> nadal RUNNING */
zassert_false(fccu_state_check_failsafe(&ctx, 1000U + FCCU_CAN_TIMEOUT_MS - 1U));
zassert_equal(ctx.state, STATE_RUNNING);

/* Odświeżenie komunikacji resetuje timer */
fccu_state_notify_can_rx(&ctx, 3500U);
zassert_false(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS - 1U));

/* Osiągnięcie timeoutu -> awaryjny STOP */
zassert_true(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS));
zassert_equal(ctx.state, STATE_STOPPED);

/* Kolejne wywołanie już w STOPPED zwraca false */
zassert_false(fccu_state_check_failsafe(&ctx, 3500U + FCCU_CAN_TIMEOUT_MS + 1000U));
}

ZTEST(fccu_state_tests, test_failsafe_ignored_outside_running) {
/* STATE_INIT */
zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
zassert_equal(ctx.state, STATE_INIT);

/* STATE_STARTING */
fccu_state_set_enable(&ctx, 1U, 1000U);
zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
zassert_equal(ctx.state, STATE_STARTING);

/* STATE_STOPPED */
fccu_state_set_enable(&ctx, 0U, 1000U);
zassert_false(fccu_state_check_failsafe(&ctx, 10000U));
zassert_equal(ctx.state, STATE_STOPPED);
}

ZTEST(fccu_state_tests, test_failsafe_uint32_wraparound) {
fccu_state_set_enable(&ctx, 1U, UINT32_MAX - 1000U);
fccu_state_step(&ctx, UINT32_MAX - 1000U);

/* Po przepełnieniu licznika minęło 2000 ms i 2999 ms -> brak timeoutu */
zassert_false(fccu_state_check_failsafe(&ctx, 999U));
zassert_false(fccu_state_check_failsafe(&ctx, 1998U));
/* Minęło dokładnie FCCU_CAN_TIMEOUT_MS (3000 ms) -> STOP */
zassert_true(fccu_state_check_failsafe(&ctx, 1999U));
zassert_equal(ctx.state, STATE_STOPPED);
}

ZTEST(fccu_state_tests, test_null_pointer_safety) {
fccu_state_init(NULL);
fccu_state_notify_can_rx(NULL, 100U);
fccu_state_set_enable(NULL, 1U, 100U);
zassert_equal(fccu_state_step(NULL, 100U), STATE_STOPPED);
zassert_false(fccu_state_check_failsafe(NULL, 100U));
}