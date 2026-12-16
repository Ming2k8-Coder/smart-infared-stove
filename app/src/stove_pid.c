#include <stdbool.h>
#include "stove_pid.h"

void StovePid_Init(StovePid_t *pid, const StovePidConfig_t *cfg)
{
    if (!pid || !cfg) {
        return;
    }
    pid->cfg = *cfg;
    StovePid_Reset(pid);
}

void StovePid_Reset(StovePid_t *pid)
{
    if (!pid) {
        return;
    }
    pid->integral_acc = 0;
    pid->prev_error = 0;
    pid->initialized = false;
}

uint32_t StovePid_Update(StovePid_t *pid, int32_t setpoint_deci_c, int32_t measured_deci_c, uint32_t dt_ms)
{
    int32_t error;
    int32_t deriv = 0;
    int64_t p_term;
    int64_t i_term;
    int64_t d_term;
    int64_t out;

    if (!pid || dt_ms == 0U) {
        return 0U;
    }

    error = setpoint_deci_c - measured_deci_c;
    if (pid->initialized) {
        deriv = ((error - pid->prev_error) * 1000) / (int32_t)dt_ms;
    }
    pid->prev_error = error;
    pid->initialized = true;

    p_term = ((int64_t)pid->cfg.kp_milli * (int64_t)error) / 1000;
    pid->integral_acc += ((int64_t)error * (int64_t)dt_ms) / 1000;

    /* Clamp integral term to prevent windup beyond output range */
    if (pid->cfg.ki_milli > 0) {
        int64_t max_i = ((int64_t)pid->cfg.out_max * 1000) / (int64_t)pid->cfg.ki_milli;
        if (pid->integral_acc > max_i) {
            pid->integral_acc = max_i;
        } else if (pid->integral_acc < -max_i) {
            pid->integral_acc = -max_i;
        }
    }

    i_term = ((int64_t)pid->cfg.ki_milli * pid->integral_acc) / 1000;
    d_term = ((int64_t)pid->cfg.kd_milli * (int64_t)deriv) / 1000;

    out = p_term + i_term + d_term;
    if (out < pid->cfg.out_min) {
        out = pid->cfg.out_min;
    } else if (out > pid->cfg.out_max) {
        out = pid->cfg.out_max;
    }

    return (uint32_t)out;
}
