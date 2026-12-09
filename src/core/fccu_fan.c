#include "fccu_fan.h"
#include "fccu_config.h"
#include <string.h>

void fccu_fan_init(fccu_fan_ctx_t *ctx) {
    if (ctx == NULL) {
        return;
    }
    memset(ctx, 0, sizeof(*ctx));
    ctx->mode = FAN_MODE_MANUAL;
}

void fccu_fan_stop(fccu_fan_ctx_t *ctx) {
    if (ctx == NULL) {
        return;
    }
    ctx->state = 0U;
    ctx->duty = FCCU_FAN_DUTY_MIN_PCT;
    ctx->pid_integral = 0;
    ctx->pid_prev_error = 0;
}

void fccu_fan_resume(fccu_fan_ctx_t *ctx) {
    if (ctx == NULL) {
        return;
    }
    ctx->pid_integral = 0;
    ctx->pid_prev_error = 0;

    if (ctx->mode == FAN_MODE_MANUAL) {
        ctx->state = (ctx->manual_state != 0U && ctx->manual_duty > FCCU_FAN_DUTY_MIN_PCT) ? 1U : 0U;
        ctx->duty  = (ctx->state != 0U) ? fccu_fan_clamp_duty(ctx->manual_duty) : FCCU_FAN_DUTY_MIN_PCT;
    }
}

void fccu_fan_set_settings(fccu_fan_ctx_t *ctx, uint8_t mode, uint16_t p, uint16_t i, uint16_t d) {
    if (ctx == NULL) {
        return;
    }
    if (mode <= FAN_MODE_PID) {
        if (ctx->mode != mode) {
            ctx->pid_integral = 0;
            ctx->pid_prev_error = 0;
        }
        ctx->mode = mode;
    }
    ctx->p_gain = p;
    ctx->i_gain = i;
    ctx->d_gain = d;

    if (ctx->mode == FAN_MODE_MANUAL) {
        fccu_fan_resume(ctx);
    }
}

void fccu_fan_set_manual_duty(fccu_fan_ctx_t *ctx, uint8_t fan_on, uint8_t duty_percent) {
    if (ctx == NULL) {
        return;
    }
    uint8_t clamped = fccu_fan_clamp_duty(duty_percent);
    ctx->manual_state = (fan_on != 0U && clamped > FCCU_FAN_DUTY_MIN_PCT) ? 1U : 0U;
    ctx->manual_duty  = (ctx->manual_state != 0U) ? clamped : FCCU_FAN_DUTY_MIN_PCT;

    if (ctx->mode == FAN_MODE_MANUAL) {
        ctx->state = ctx->manual_state;
        ctx->duty  = ctx->manual_duty;
    }
}

void fccu_fan_set_manual(fccu_fan_ctx_t *ctx, uint8_t fan_on) {
    fccu_fan_set_manual_duty(ctx, fan_on, FCCU_FAN_DUTY_MAX_PCT);
}

uint8_t fccu_fan_clamp_duty(uint8_t duty_percent) {
    return (duty_percent > FCCU_FAN_DUTY_MAX_PCT) ? FCCU_FAN_DUTY_MAX_PCT : duty_percent;
}

void fccu_fan_step(fccu_fan_ctx_t *ctx, bool is_running, bool temp_valid, uint8_t current_temp_c) {
    if (ctx == NULL || !is_running) {
        return;
    }

    if (ctx->mode == FAN_MODE_MANUAL) {
        return;
    }

    /* Błąd czujnika NTC -> wymuś bezpieczne chłodzenie 100% zamiast traktować jako 0 C */
    if (!temp_valid) {
        ctx->state = 1U;
        ctx->duty = FCCU_FAN_DUTY_MAX_PCT;
        ctx->pid_integral = 0;
        ctx->pid_prev_error = 0;
        return;
    }

    switch (ctx->mode) {
        case FAN_MODE_LINEAR:
            if (current_temp_c >= FCCU_FAN_LINEAR_ON_TEMP_C) {
                ctx->state = 1U;
                ctx->duty = FCCU_FAN_DUTY_MAX_PCT;
            } else if (current_temp_c <= FCCU_FAN_LINEAR_OFF_TEMP_C) {
                ctx->state = 0U;
                ctx->duty = FCCU_FAN_DUTY_MIN_PCT;
            }
            break;

        case FAN_MODE_PID: {
            int32_t error = (int32_t)current_temp_c - FCCU_FAN_PID_SETPOINT_C;
            ctx->pid_integral += error;

            int32_t p_term = (int32_t)ctx->p_gain * error;
            int32_t i_term = (int32_t)ctx->i_gain * ctx->pid_integral;
            int32_t d_term = (int32_t)ctx->d_gain * (error - ctx->pid_prev_error);

            ctx->pid_prev_error = error;
            int32_t output = p_term + i_term + d_term;

            if (output >= (int32_t)FCCU_FAN_DUTY_MAX_PCT) {
                output = (int32_t)FCCU_FAN_DUTY_MAX_PCT;
                if (error > 0) {
                    ctx->pid_integral -= error;
                }
            } else if (error <= 0 || output <= (int32_t)FCCU_FAN_DUTY_MIN_PCT) {
                output = (int32_t)FCCU_FAN_DUTY_MIN_PCT;
                ctx->pid_integral = 0;
            }

            ctx->duty = (uint8_t)output;
            ctx->state = (ctx->duty > 0U) ? 1U : 0U;
            break;
        }

        default:
            break;
    }
}