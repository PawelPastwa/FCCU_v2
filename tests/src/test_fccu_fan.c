#include <zephyr/ztest.h>
#include "fccu_fan.h"
#include "fccu_config.h"

static fccu_fan_ctx_t ctx;

static void before_each(void *f) {
    ARG_UNUSED(f);
    fccu_fan_init(&ctx);
}

ZTEST_SUITE(fccu_fan_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_fan_tests, test_init_defaults) {
zassert_equal(ctx.mode, FAN_MODE_MANUAL);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);
zassert_equal(ctx.manual_state, 0U);
zassert_equal(ctx.manual_duty, 0U);
zassert_equal(ctx.p_gain, 0U);
zassert_equal(ctx.i_gain, 0U);
zassert_equal(ctx.d_gain, 0U);
zassert_equal(ctx.pid_integral, 0);
zassert_equal(ctx.pid_prev_error, 0);
}

ZTEST(fccu_fan_tests, test_clamp_duty_upper_bound) {
zassert_equal(fccu_fan_clamp_duty(0U), 0U);
zassert_equal(fccu_fan_clamp_duty(55U), 55U);
zassert_equal(fccu_fan_clamp_duty(100U), 100U);
zassert_equal(fccu_fan_clamp_duty(101U), 100U);
zassert_equal(fccu_fan_clamp_duty(255U), FCCU_FAN_DUTY_MAX_PCT);
}

ZTEST(fccu_fan_tests, test_manual_duty_stop_and_resume) {
fccu_fan_set_manual_duty(&ctx, 1U, 65U);
zassert_equal(ctx.manual_state, 1U);
zassert_equal(ctx.manual_duty, 65U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, 65U);

/* Saturacja wypełnienia > 100% */
fccu_fan_set_manual_duty(&ctx, 1U, 140U);
zassert_equal(ctx.manual_duty, FCCU_FAN_DUTY_MAX_PCT);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

/* on=1 z duty=0 traktowane jako wyłączony */
fccu_fan_set_manual_duty(&ctx, 1U, 0U);
zassert_equal(ctx.manual_state, 0U);
zassert_equal(ctx.manual_duty, 0U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);

/* on=0 z niezerowym duty również wyłącza */
fccu_fan_set_manual_duty(&ctx, 0U, 80U);
zassert_equal(ctx.manual_state, 0U);
zassert_equal(ctx.manual_duty, 0U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);

/* Stop zeruje aktywne wyjście, ale resume odtwarza zapisaną nastawę ręczną */
fccu_fan_set_manual_duty(&ctx, 1U, 40U);
fccu_fan_stop(&ctx);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);
zassert_equal(ctx.manual_state, 1U);
zassert_equal(ctx.manual_duty, 40U);

fccu_fan_resume(&ctx);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, 40U);

/* Skrót fccu_fan_set_manual ustawia 100% lub 0% */
fccu_fan_set_manual(&ctx, 1U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
}

ZTEST(fccu_fan_tests, test_manual_duty_stored_without_overwriting_auto_mode) {
fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);
fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_ON_TEMP_C);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

/* Zmiana nastawy ręcznej w trybie LINEAR nie nadpisuje aktywnego wyjścia */
fccu_fan_set_manual_duty(&ctx, 1U, 30U);
zassert_equal(ctx.manual_state, 1U);
zassert_equal(ctx.manual_duty, 30U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

/* Po powrocie do trybu MANUAL nastawa zostaje odtworzona */
fccu_fan_set_settings(&ctx, FAN_MODE_MANUAL, 0U, 0U, 0U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, 30U);
}

ZTEST(fccu_fan_tests, test_step_ignored_when_not_running) {
fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);

fccu_fan_step(&ctx, false, true, 50U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);

/* Poza RUNNING nawet błąd NTC nie uruchamia wentylatora */
fccu_fan_step(&ctx, false, false, 0U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);
}

ZTEST(fccu_fan_tests, test_linear_hysteresis_and_ntc_recovery) {
fccu_fan_set_settings(&ctx, FAN_MODE_LINEAR, 0U, 0U, 0U);

/* Start ze stanu wyłączonego: w strefie histerezy (32 C) pozostaje 0% */
fccu_fan_step(&ctx, true, true, 32U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);

/* Przekroczenie progu włączenia (35 C) -> 100% */
fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_ON_TEMP_C);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

/* W strefie histerezy (32 C) wentylator utrzymuje 100% */
fccu_fan_step(&ctx, true, true, 32U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

/* Spadek do progu wyłączenia (30 C) -> 0% */
fccu_fan_step(&ctx, true, true, FCCU_FAN_LINEAR_OFF_TEMP_C);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);

/* Błąd NTC -> awaryjne 100%, a po odzyskaniu poprawnego odczytu (28 C) -> powrót do 0% */
fccu_fan_step(&ctx, true, false, 0U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);

fccu_fan_step(&ctx, true, true, 28U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MIN_PCT);
}

ZTEST(fccu_fan_tests, test_manual_mode_ignores_ntc_error) {
fccu_fan_set_manual_duty(&ctx, 1U, 45U);

fccu_fan_step(&ctx, true, false, 0U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, 45U);
}

ZTEST(fccu_fan_tests, test_pid_and_anti_windup) {
fccu_fan_set_settings(&ctx, FAN_MODE_PID, 10U, 2U, 0U);

/* error = 5 -> P=50, I=10 -> 60% */
fccu_fan_step(&ctx, true, true, 35U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, 60U);
zassert_equal(ctx.pid_integral, 5);

/* Nasycenie przy 50 C -> 100%, anti-windup blokuje przyrost całki */
fccu_fan_step(&ctx, true, true, 50U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
zassert_equal(ctx.pid_integral, 5);

/* Spadek poniżej setpointu zeruje całkę i wyjście */
fccu_fan_step(&ctx, true, true, 25U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.duty, 0U);
zassert_equal(ctx.pid_integral, 0);
}

ZTEST(fccu_fan_tests, test_pid_derivative_term_and_ntc_failsafe) {
fccu_fan_set_settings(&ctx, FAN_MODE_PID, 5U, 0U, 4U);

/* Krok 1: error = 4, prev = 0 -> P=20, D=16 -> 36% */
fccu_fan_step(&ctx, true, true, 34U);
zassert_equal(ctx.duty, 36U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.pid_prev_error, 4);

/* Krok 2: error = 4, prev = 4 -> P=20, D=0 -> 20% */
fccu_fan_step(&ctx, true, true, 34U);
zassert_equal(ctx.duty, 20U);
zassert_equal(ctx.state, 1U);

/* Krok 3: gwałtowny spadek temp (error = 1, prev = 4) -> P=5, D=-12 -> -7 -> odcięcie do 0% */
fccu_fan_step(&ctx, true, true, 31U);
zassert_equal(ctx.duty, 0U);
zassert_equal(ctx.state, 0U);
zassert_equal(ctx.pid_integral, 0);
zassert_equal(ctx.pid_prev_error, 1);

/* Błąd NTC w PID -> 100% i wyzerowanie całki oraz poprzedniego błędu */
fccu_fan_step(&ctx, true, false, 0U);
zassert_equal(ctx.state, 1U);
zassert_equal(ctx.duty, FCCU_FAN_DUTY_MAX_PCT);
zassert_equal(ctx.pid_integral, 0);
zassert_equal(ctx.pid_prev_error, 0);
}

ZTEST(fccu_fan_tests, test_invalid_mode_and_pid_reset_on_mode_change) {
/* Uruchom PID i nabij całkę */
fccu_fan_set_settings(&ctx, FAN_MODE_PID, 5U, 2U, 1U);
fccu_fan_step(&ctx, true, true, 35U);
zassert_true(ctx.pid_integral > 0);
zassert_equal(ctx.pid_prev_error, 5);

/* Aktualizacja samych nastaw w tym samym trybie PID nie zeruje całki */
fccu_fan_set_settings(&ctx, FAN_MODE_PID, 6U, 3U, 2U);
zassert_equal(ctx.mode, FAN_MODE_PID);
zassert_equal(ctx.p_gain, 6U);
zassert_equal(ctx.i_gain, 3U);
zassert_equal(ctx.d_gain, 2U);
zassert_true(ctx.pid_integral > 0);

/* Nieprawidłowy tryb (np. 3) ma zostać zignorowany */
fccu_fan_set_settings(&ctx, 3U, 5U, 2U, 1U);
zassert_equal(ctx.mode, FAN_MODE_PID);

/* Zmiana trybu na MANUAL ma wyzerować całkę i poprzedni błąd */
fccu_fan_set_settings(&ctx, FAN_MODE_MANUAL, 5U, 2U, 1U);
zassert_equal(ctx.mode, FAN_MODE_MANUAL);
zassert_equal(ctx.pid_integral, 0);
zassert_equal(ctx.pid_prev_error, 0);
}

ZTEST(fccu_fan_tests, test_null_pointer_safety) {
fccu_fan_init(NULL);
fccu_fan_stop(NULL);
fccu_fan_resume(NULL);
fccu_fan_set_settings(NULL, FAN_MODE_PID, 1U, 1U, 1U);
fccu_fan_set_manual(NULL, 1U);
fccu_fan_set_manual_duty(NULL, 1U, 50U);
fccu_fan_step(NULL, true, true, 35U);
}