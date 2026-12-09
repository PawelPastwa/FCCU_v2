#include <zephyr/ztest.h>
#include "fccu_flow.h"

static fccu_flow_ctx_t ctx;

static void before_each(void *f) {
    ARG_UNUSED(f);
    fccu_flow_init(&ctx);
}

ZTEST_SUITE(fccu_flow_tests, NULL, NULL, before_each, NULL, NULL);

ZTEST(fccu_flow_tests, test_init_defaults) {
zassert_equal(ctx.current_flow_x100, 0U);
zassert_equal(ctx.current_flow_x1000, 0U);
zassert_equal(ctx.total_volume_x1000, 0U);
zassert_equal(ctx.total_volume_consumed_ln, 0U);
zassert_equal(ctx.total_pulses, 0ULL);
}

ZTEST(fccu_flow_tests, test_flow_calc_x100_and_saturation) {
zassert_equal(fccu_flow_calc_x100(0U), 0U);
zassert_equal(fccu_flow_calc_x100(100U), 600U);
zassert_equal(fccu_flow_calc_x100(250U), 1500U);
/* Ochrona przed przepełnieniem uint16_t */
zassert_equal(fccu_flow_calc_x100(50000U), UINT16_MAX);
}

ZTEST(fccu_flow_tests, test_flow_calc_x1000_from_period_us) {
/* Brak przepływu (period == 0) */
zassert_equal(fccu_flow_calc_x1000_from_period_us(0U), 0U);

/* 1 Hz (okres 1 s = 1 000 000 us) przy K=1000 -> 0.060 Ln/min (60) */
zassert_equal(fccu_flow_calc_x1000_from_period_us(1000000U), 60U);

/* 100 Hz (okres 10 ms = 10 000 us) -> 6.000 Ln/min (6000) */
zassert_equal(fccu_flow_calc_x1000_from_period_us(10000U), 6000U);

/* 1000 Hz (okres 1 ms = 1 000 us) -> 60.000 Ln/min (60000) */
zassert_equal(fccu_flow_calc_x1000_from_period_us(1000U), 60000U);

/* Minimalny okres 1 us -> 60 000.000 Ln/min bez przepełnienia */
zassert_equal(fccu_flow_calc_x1000_from_period_us(1U), 60000000U);
}

ZTEST(fccu_flow_tests, test_volume_calc_x1000_and_saturation) {
zassert_equal(fccu_flow_calc_volume_x1000(0ULL), 0U);
zassert_equal(fccu_flow_calc_volume_x1000(1ULL), 1U);
zassert_equal(fccu_flow_calc_volume_x1000(1234ULL), 1234U);

/* Ochrona przed przepełnieniem uint32_t */
uint64_t overflow_pulses = (uint64_t)UINT32_MAX + 500ULL;
zassert_equal(fccu_flow_calc_volume_x1000(overflow_pulses), UINT32_MAX);
}

ZTEST(fccu_flow_tests, test_update_1s_accumulation_and_reset) {
/* 100 imp/s -> 6.00 Ln/min (600 / 6000), objętość 0.100 Ln (100 / 10) */
fccu_flow_update_1s(&ctx, 100U);
zassert_equal(ctx.total_pulses, 100ULL);
zassert_equal(ctx.current_flow_x100, 600U);
zassert_equal(ctx.current_flow_x1000, 6000U);
zassert_equal(ctx.total_volume_x1000, 100U);
zassert_equal(ctx.total_volume_consumed_ln, 10U);

fccu_flow_update_1s(&ctx, 155U);
zassert_equal(ctx.total_pulses, 255ULL);
zassert_equal(ctx.total_volume_x1000, 255U);
zassert_equal(ctx.total_volume_consumed_ln, 25U);

/* Reset zeruje objętość i impulsy, nie kasując bieżącego przepływu */
fccu_flow_reset_volume(&ctx);
zassert_equal(ctx.total_pulses, 0ULL);
zassert_equal(ctx.total_volume_x1000, 0U);
zassert_equal(ctx.total_volume_consumed_ln, 0U);
zassert_equal(ctx.current_flow_x100, 930U);
}

ZTEST(fccu_flow_tests, test_update_fast_rounding_and_saturation) {
/* period = 11000 us -> flow_x1000 = 5454 -> zaokrąglenie w dół: (5454+5)/10 = 545 */
fccu_flow_update_fast(&ctx, 11000U, 1000ULL);
zassert_equal(ctx.total_pulses, 1000ULL);
zassert_equal(ctx.current_flow_x1000, 5454U);
zassert_equal(ctx.current_flow_x100, 545U);
zassert_equal(ctx.total_volume_x1000, 1000U);
zassert_equal(ctx.total_volume_consumed_ln, 100U);

/* period = 13000 us -> flow_x1000 = 4615 -> zaokrąglenie w górę: (4615+5)/10 = 462 */
fccu_flow_update_fast(&ctx, 13000U, 1235ULL);
zassert_equal(ctx.current_flow_x1000, 4615U);
zassert_equal(ctx.current_flow_x100, 462U);
zassert_equal(ctx.total_volume_x1000, 1235U);
zassert_equal(ctx.total_volume_consumed_ln, 123U);

/* Bardzo krótki okres (50 us) -> flow_x1000 = 1 200 000, a flow_x100 nasyca się do UINT16_MAX */
fccu_flow_update_fast(&ctx, 50U, 2000ULL);
zassert_equal(ctx.current_flow_x1000, 1200000U);
zassert_equal(ctx.current_flow_x100, UINT16_MAX);

/* Brak przepływu (period == 0) zeruje bieżący przepływ, zachowując sumaryczną objętość */
fccu_flow_update_fast(&ctx, 0U, 2000ULL);
zassert_equal(ctx.current_flow_x1000, 0U);
zassert_equal(ctx.current_flow_x100, 0U);
zassert_equal(ctx.total_volume_x1000, 2000U);
}

ZTEST(fccu_flow_tests, test_null_pointer_safety) {
fccu_flow_init(NULL);
fccu_flow_reset_volume(NULL);
fccu_flow_update_1s(NULL, 100U);
fccu_flow_update_fast(NULL, 10000U, 500ULL);
}