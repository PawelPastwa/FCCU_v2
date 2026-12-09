#include <zephyr/ztest.h>
#include "fccu_config.h"
#include "core/fccu_scaling.h"

ZTEST_SUITE(fccu_scaling_tests, NULL, NULL, NULL, NULL, NULL);

ZTEST(fccu_scaling_tests, test_divider_and_voltage) {
/* Dzielnik 10k/15k: V_in = V_adc * 5 / 3 */
zassert_equal(scale_div_10k_15k_mv(0), 0);
zassert_equal(scale_div_10k_15k_mv(1500), 2500);
zassert_equal(scale_div_10k_15k_mv(3000), 5000);

/* Napięcie stosu FC_V: V_in = V_adc * 121 / 43, wynik w [V * 100] */
zassert_equal(calc_fc_voltage_x100(0), 0);
zassert_equal(calc_fc_voltage_x100(4300), 1210); /* 12.10 V */
zassert_equal(calc_fc_voltage_x100(8600), 2420); /* 24.20 V */
}

ZTEST(fccu_scaling_tests, test_lp_pressure_bounds_midpoint_and_guards) {
/* Ujemny odczyt, poniżej i na progu min (V_in <= 500 mV -> V_adc <= 300 mV) */
zassert_equal(calc_pressure_x100(-100, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);
zassert_equal(calc_pressure_x100(200, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);
zassert_equal(calc_pressure_x100(300, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 0U);

/* Środek zakresu (V_adc = 1500 mV -> V_in = 2500 mV -> 5.00 bar) */
zassert_equal(calc_pressure_x100(1500, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 500U);

/* Na progu i powyżej max (V_in >= 4500 mV -> V_adc >= 2700 mV) */
zassert_equal(calc_pressure_x100(2700, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 1000U);
zassert_equal(calc_pressure_x100(3000, FCCU_LP_MV_MIN, FCCU_LP_MV_MAX, FCCU_LP_MAX_BAR_X100), 1000U);

/* Ochrona przed błędną konfiguracją zakresu (brak dzielenia przez zero) */
zassert_equal(calc_pressure_x100(1500, 4500, 4500, 1000), 0U);
zassert_equal(calc_pressure_x100(1500, 4500, 500, 1000), 0U);
zassert_equal(calc_pressure_x100(1500, 500, 4500, 0), 0U);
}

ZTEST(fccu_scaling_tests, test_hp_pressure_full_range_without_overflow) {
/* Dolna granica (0.00 bar) */
zassert_equal(calc_pressure_x100(300, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 0U);

/* Środek zakresu (V_adc = 1500 mV -> V_in = 2500 mV -> 175.00 bar) */
zassert_equal(calc_pressure_x100(1500, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 17500U);

/* Górna granica i saturacja (350.00 bar) */
zassert_equal(calc_pressure_x100(2700, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 35000U);
zassert_equal(calc_pressure_x100(3100, FCCU_HP_MV_MIN, FCCU_HP_MV_MAX, FCCU_HP_MAX_BAR_X100), 35000U);
}

ZTEST(fccu_scaling_tests, test_fc_current_zero_pos_neg) {
/* 0 A przy V_in = 2500 mV (V_adc = 1500 mV) */
zassert_equal(calc_fc_current_x100(1500), 0);

/* +10.00 A przy V_in = 3500 mV (V_adc = 2100 mV) */
zassert_equal(calc_fc_current_x100(2100), 1000);

/* -10.00 A przy V_in = 1500 mV (V_adc = 900 mV) */
zassert_equal(calc_fc_current_x100(900), -1000);
}

ZTEST(fccu_scaling_tests, test_fc_temp_invalid_range_and_null_safety) {
int16_t temp_x100 = 1234;

/* Ochrona przed NULL */
zassert_false(calc_fc_temp_x100(1800, NULL));

/* Poza zakresem (0, 3070) mV -> zwraca false i nie nadpisuje wyjścia */
zassert_false(calc_fc_temp_x100(-10, &temp_x100));
zassert_false(calc_fc_temp_x100(0, &temp_x100));
zassert_false(calc_fc_temp_x100(10, &temp_x100)); /* v_sens <= 1.0 mV po podzieleniu przez 11 */
zassert_false(calc_fc_temp_x100(FCCU_FC_TEMP_ADC_MAX_MV, &temp_x100));
zassert_false(calc_fc_temp_x100(3300, &temp_x100));
zassert_equal(temp_x100, 1234);
}

ZTEST(fccu_scaling_tests, test_fc_temp_ntc_gain11_points_and_clamp) {
#if !FCCU_FC_TEMP_TYPE_PT1000
int16_t temp_x100 = 0;

/* Punkt tuż poniżej górnej granicy ADC (3069 mV) -> poprawny odczyt ~26.80 C */
zassert_true(calc_fc_temp_x100(FCCU_FC_TEMP_ADC_MAX_MV - 1, &temp_x100));
zassert_within(temp_x100, 2680, 15);

/* Punkty charakterystyczne NTC 1k (Beta=3950, R58=10k, Gain=11) */
zassert_true(calc_fc_temp_x100(2700, &temp_x100));
zassert_within(temp_x100, 3000, 15); /* ~30.00 C */

zassert_true(calc_fc_temp_x100(2217, &temp_x100));
zassert_within(temp_x100, 3500, 15); /* ~35.00 C */

zassert_true(calc_fc_temp_x100(1828, &temp_x100));
zassert_within(temp_x100, 4000, 15); /* ~40.00 C */

zassert_true(calc_fc_temp_x100(1257, &temp_x100));
zassert_within(temp_x100, 5000, 15); /* ~50.00 C */

zassert_true(calc_fc_temp_x100(455, &temp_x100));
zassert_within(temp_x100, 8000, 20); /* ~80.00 C */

/* Skrajnie niskie napięcie (zwarcie NTC) -> górny clamp 200.00 C */
zassert_true(calc_fc_temp_x100(12, &temp_x100));
zassert_equal(temp_x100, 20000);
#endif
}