#ifndef INZYNIERKA_FCCU_SCALING_H
#define INZYNIERKA_FCCU_SCALING_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "fccu_config.h"

static inline int32_t scale_div_10k_15k_mv(int32_t adc_mv) {
    return (adc_mv * FCCU_DIV_10K_15K_NUM) / FCCU_DIV_10K_15K_DEN;
}

/* Zwraca napięcie stosu w [V * 100] (skala DBC 0.01 V) */
static inline int16_t calc_fc_voltage_x100(int32_t adc_mv) {
    int32_t vin_mv = (adc_mv * FCCU_DIV_FC_V_NUM) / FCCU_DIV_FC_V_DEN;
    return (int16_t)(vin_mv / 10); /* mV / 10 == V * 100 */
}

/* Zwraca ciśnienie w [bar * 100] (skala DBC 0.01 bar) */
static inline uint16_t calc_pressure_x100(int32_t adc_mv, int32_t mv_min, int32_t mv_max, int32_t max_bar_x100) {
    if (mv_max <= mv_min || max_bar_x100 <= 0) {
        return 0U;
    }

    int32_t vin_mv = scale_div_10k_15k_mv(adc_mv);
    if (vin_mv <= mv_min) {
        return 0U;
    }
    if (vin_mv >= mv_max) {
        return (uint16_t)max_bar_x100;
    }

    int64_t num = (int64_t)(vin_mv - mv_min) * (int64_t)max_bar_x100;
    return (uint16_t)(num / (int64_t)(mv_max - mv_min));
}

/* Zwraca prąd ogniwa w [A * 100] (skala DBC 0.01 A) */
static inline int16_t calc_fc_current_x100(int32_t adc_mv) {
    int32_t vin_mv = scale_div_10k_15k_mv(adc_mv);
    return (int16_t)(((vin_mv - FCCU_FC_C_ZERO_MV) * 100) / FCCU_FC_C_SENS_MV_PER_A);
}

#if !FCCU_FC_TEMP_TYPE_PT1000
static inline float fccu_approx_ln(float x) {
    int k = 0;
    while (x > 1.5f) {
        x *= 0.5f;
        k++;
    }
    while (x < 0.75f) {
        x *= 2.0f;
        k--;
    }
    float y  = (x - 1.0f) / (x + 1.0f);
    float y2 = y * y;
    float s  = y * (1.0f + y2 * ((1.0f / 3.0f) + y2 * ((1.0f / 5.0f) + y2 * (1.0f / 7.0f))));
    return 2.0f * s + (float)k * 0.69314718f;
}
#endif

/* Przelicza napięcie ADC termistora ogniwa [mV] na temperaturę [degC * 100].
 * Zwraca false, gdy pomiar wypada poza dopuszczalnym zakresem (0, 3070) mV. */
static inline bool calc_fc_temp_x100(int32_t adc_mv, int16_t *out_temp_x100) {
    if (out_temp_x100 == NULL) {
        return false;
    }

    if (adc_mv <= 0 || adc_mv >= FCCU_FC_TEMP_ADC_MAX_MV) {
        return false;
    }

    float v_sens = ((float)adc_mv * (float)FCCU_FC_TEMP_OPAMP_GAIN_DEN) /
                   (float)FCCU_FC_TEMP_OPAMP_GAIN_NUM;
    if (v_sens <= 1.0f || v_sens >= (float)(FCCU_FC_TEMP_VCC_MV - 1)) {
        return false;
    }

    float r_th = (float)FCCU_FC_TEMP_PULLUP_OHM * v_sens /
                 ((float)FCCU_FC_TEMP_VCC_MV - v_sens);
    float temp_c;

#if FCCU_FC_TEMP_TYPE_PT1000
    temp_c = (r_th - (float)FCCU_FC_TEMP_R25_OHM) / 3.851f;
#else
    float inv_t = (1.0f / 298.15f) +
                  (fccu_approx_ln(r_th / (float)FCCU_FC_TEMP_R25_OHM) / (float)FCCU_FC_TEMP_NTC_BETA_K);
    temp_c = (1.0f / inv_t) - 273.15f;
#endif

    if (temp_c < -50.0f) {
        temp_c = -50.0f;
    } else if (temp_c > 200.0f) {
        temp_c = 200.0f;
    }

    *out_temp_x100 = (int16_t)(temp_c * 100.0f);
    return true;
}

#endif //INZYNIERKA_FCCU_SCALING_H