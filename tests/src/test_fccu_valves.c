#include <zephyr/ztest.h>
#include "fccu_valves.h"
#include "fccu_config.h"

static fccu_valves_ctx_t ctx;

static void before_each(void *f) {
    ARG_UNUSED(f);
    fccu_valves_init(&ctx);
}

ZTEST_SUITE(fccu_valves_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_valves_tests, test_init_defaults) {
zassert_equal(ctx.main_valve, 0U);
zassert_equal(ctx.purge_valve, 0U);
zassert_equal(ctx.purge_mode, PURGE_MODE_TIME);
zassert_equal(ctx.purge_interval_s, 0U);
zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_DEFAULT_MS);
zassert_equal(ctx.purge_voltage_threshold_mv, FCCU_PURGE_VOLTAGE_DEFAULT_MV);
zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);
zassert_equal(ctx.last_purge_time_ms, 0U);
}

ZTEST(fccu_valves_tests, test_purge_blocked_outside_running) {
zassert_false(fccu_valves_start_purge(&ctx, false, 0U));
zassert_equal(ctx.purge_valve, 0U);
}

ZTEST(fccu_valves_tests, test_main_valve_normalization_toggle_and_reset) {
fccu_valves_set_main(&ctx, 5U);
zassert_equal(ctx.main_valve, 1U);

fccu_valves_set_main(&ctx, 0U);
zassert_equal(ctx.main_valve, 0U);

fccu_valves_toggle_main(&ctx);
zassert_equal(ctx.main_valve, 1U);

zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
zassert_equal(ctx.purge_valve, 1U);

fccu_valves_reset_outputs(&ctx);
zassert_equal(ctx.main_valve, 0U);
zassert_equal(ctx.purge_valve, 0U);
}

ZTEST(fccu_valves_tests, test_anti_idiot_duration_bounds) {
zassert_true(fccu_valves_set_settings(&ctx, 15U, FCCU_PURGE_DURATION_MIN_MS, false, 0U, 0U, 0U));
zassert_equal(ctx.purge_interval_s, 15U);
zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MIN_MS);

zassert_true(fccu_valves_set_settings(&ctx, 20U, FCCU_PURGE_DURATION_MAX_MS, false, 0U, 0U, 0U));
zassert_equal(ctx.purge_interval_s, 20U);
zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MAX_MS);

/* Wartości poza zakresem muszą zostać odrzucone bez nadpisania poprawnego czasu purge */
zassert_false(fccu_valves_set_settings(&ctx, 25U, FCCU_PURGE_DURATION_MIN_MS - 1U, false, 0U, 0U, 0U));
zassert_false(fccu_valves_set_settings(&ctx, 25U, FCCU_PURGE_DURATION_MAX_MS + 1U, false, 0U, 0U, 0U));
zassert_equal(ctx.purge_duration_ms, FCCU_PURGE_DURATION_MAX_MS);
}

ZTEST(fccu_valves_tests, test_settings_voltage_cfg_and_legacy_preservation) {
/* Ustawienie pełnej konfiguracji z trybem napięciowym */
zassert_true(fccu_valves_set_settings(&ctx, 30U, 150U, true, PURGE_MODE_VOLTAGE, 19500U, 8U));
zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
zassert_equal(ctx.purge_voltage_threshold_mv, 19500U);
zassert_equal(ctx.purge_voltage_cooldown_s, 8U);

/* Cooldown == 0 przywraca wartość domyślną; niepoprawny mode (> PURGE_MODE_BOTH) jest ignorowany */
zassert_true(fccu_valves_set_settings(&ctx, 30U, 150U, true, 99U, 18000U, 0U));
zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
zassert_equal(ctx.purge_voltage_threshold_mv, 18000U);
zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);

/* Stara 4-bajtowa ramka (has_voltage_cfg == false) zachowuje dotychczasowe nastawy napięciowe */
zassert_true(fccu_valves_set_settings(&ctx, 12U, 200U, false, PURGE_MODE_TIME, 12345U, 99U));
zassert_equal(ctx.purge_interval_s, 12U);
zassert_equal(ctx.purge_duration_ms, 200U);
zassert_equal(ctx.purge_mode, PURGE_MODE_VOLTAGE);
zassert_equal(ctx.purge_voltage_threshold_mv, 18000U);
zassert_equal(ctx.purge_voltage_cooldown_s, FCCU_PURGE_VOLTAGE_COOLDOWN_DEFAULT_S);
}

ZTEST(fccu_valves_tests, test_manual_purge_retrigger_blocked_until_closed) {
zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
zassert_equal(ctx.purge_valve, 1U);
zassert_equal(ctx.last_purge_time_ms, 1000U);

/* Próba ponownego otwarcia przed zamknięciem -> zablokowana */
zassert_false(fccu_valves_start_purge(&ctx, true, 1050U));
zassert_equal(ctx.last_purge_time_ms, 1000U);

/* Po zamknięciu można otworzyć ponownie */
fccu_valves_close_purge(&ctx);
zassert_equal(ctx.purge_valve, 0U);
zassert_true(fccu_valves_start_purge(&ctx, true, 2000U));
zassert_equal(ctx.purge_valve, 1U);
zassert_equal(ctx.last_purge_time_ms, 2000U);
}

ZTEST(fccu_valves_tests, test_auto_purge_guards) {
fccu_valves_set_settings(&ctx, 5U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
fccu_valves_sync_purge_timer(&ctx, 1000U);

/* Zamknięty zawór główny -> brak auto-purge */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 10000U, true, 18000));

/* Otwarty zawór główny, ale poza RUNNING -> brak auto-purge */
fccu_valves_set_main(&ctx, 1U);
zassert_false(fccu_valves_check_auto_purge(&ctx, false, 10000U, true, 18000));

/* Interwał == 0 w trybie TIME -> auto-purge wyłączony */
fccu_valves_set_settings(&ctx, 0U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 100000U, true, 18000));

/* Gdy zawór purge jest już otwarty -> brak ponownego wyzwolenia */
fccu_valves_set_settings(&ctx, 5U, 100U, true, PURGE_MODE_TIME, 20000U, 5U);
zassert_true(fccu_valves_start_purge(&ctx, true, 1000U));
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 18000));
}

ZTEST(fccu_valves_tests, test_auto_purge_time_mode_and_wraparound) {
fccu_valves_set_main(&ctx, 1U);
fccu_valves_set_settings(&ctx, 10U, 200U, true, PURGE_MODE_TIME, 20000U, 5U);
fccu_valves_sync_purge_timer(&ctx, UINT32_MAX - 4000U);

/* Minęło 9999 ms (po przepełnieniu uint32_t) -> za wcześnie */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 5998U, false, 0));
/* Minęło dokładnie 10000 ms -> wyzwolenie */
zassert_true(fccu_valves_check_auto_purge(&ctx, true, 5999U, false, 0));
zassert_equal(ctx.purge_valve, 1U);
zassert_equal(ctx.last_purge_time_ms, 5999U);
}

ZTEST(fccu_valves_tests, test_auto_purge_voltage_mode_conditions) {
fccu_valves_set_main(&ctx, 1U);
fccu_valves_set_settings(&ctx, 5U, 150U, true, PURGE_MODE_VOLTAGE, 20000U, 5U);
fccu_valves_sync_purge_timer(&ctx, 1000U);

/* Nieważne napięcie z MCU (brak aktualnej ramki 0x104) -> brak wyzwolenia */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 10000U, false, 18000));

/* Napięcie powyżej progu nawet po upływie interwału czasowego -> brak wyzwolenia w trybie VOLTAGE */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 20001));

/* Napięcie poniżej FCCU_PURGE_VOLTAGE_MIN_VALID_MV (ogniwo wyłączone) -> brak fałszywego purge */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, FCCU_PURGE_VOLTAGE_MIN_VALID_MV - 1));

/* Napięcie w zakresie, ale przed upływem cooldownu (4999 ms < 5000 ms) -> za wcześnie */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 5999U, true, 20000));

/* Dokładnie na progu i dokładnie po cooldownie (5000 ms) -> wyzwolenie */
zassert_true(fccu_valves_check_auto_purge(&ctx, true, 6000U, true, 20000));
zassert_equal(ctx.purge_valve, 1U);
fccu_valves_close_purge(&ctx);

/* Dolna granica ważności napięcia (dokładnie FCCU_PURGE_VOLTAGE_MIN_VALID_MV) po cooldownie -> wyzwolenie */
zassert_true(fccu_valves_check_auto_purge(&ctx, true, 11000U, true, FCCU_PURGE_VOLTAGE_MIN_VALID_MV));
fccu_valves_close_purge(&ctx);

/* Próg 0 mV wyłącza przedmuch napięciowy */
fccu_valves_set_settings(&ctx, 5U, 150U, true, PURGE_MODE_VOLTAGE, 0U, 5U);
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 20000U, true, 10000));
}

ZTEST(fccu_valves_tests, test_auto_purge_both_mode_triggers_on_either) {
fccu_valves_set_main(&ctx, 1U);
fccu_valves_set_settings(&ctx, 20U, 150U, true, PURGE_MODE_BOTH, 20000U, 5U);
fccu_valves_sync_purge_timer(&ctx, 1000U);

/* Wyzwolenie od spadku napięcia po cooldownie (6000 ms), zanim upłynie interwał czasowy 20 s */
zassert_true(fccu_valves_check_auto_purge(&ctx, true, 6000U, true, 19000));
zassert_equal(ctx.purge_valve, 1U);
fccu_valves_close_purge(&ctx);

/* Napięcie wróciło powyżej progu -> po 19999 ms jeszcze nie, po 20000 ms wyzwala timer */
zassert_false(fccu_valves_check_auto_purge(&ctx, true, 25999U, true, 24000));
zassert_true(fccu_valves_check_auto_purge(&ctx, true, 26000U, true, 24000));
zassert_equal(ctx.purge_valve, 1U);
}

ZTEST(fccu_valves_tests, test_null_pointer_safety) {
fccu_valves_init(NULL);
fccu_valves_reset_outputs(NULL);
fccu_valves_sync_purge_timer(NULL, 100U);
fccu_valves_set_main(NULL, 1U);
fccu_valves_toggle_main(NULL);
zassert_false(fccu_valves_set_settings(NULL, 10U, 100U, true, PURGE_MODE_TIME, 20000U, 5U));
zassert_false(fccu_valves_start_purge(NULL, true, 100U));
fccu_valves_close_purge(NULL);
zassert_false(fccu_valves_check_auto_purge(NULL, true, 10000U, true, 18000));
}