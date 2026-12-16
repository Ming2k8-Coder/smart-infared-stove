#ifndef STOVE_PID_H
#define STOVE_PID_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int32_t kp_milli;      /* Proportional gain in milli-permille per deci-C */
    int32_t ki_milli;      /* Integral gain in milli-permille per (deci-C * s) */
    int32_t kd_milli;      /* Derivative gain */
    int32_t out_min;       /* 0 permille */
    int32_t out_max;       /* 1000 permille */
} StovePidConfig_t;

typedef struct {
    StovePidConfig_t cfg;
    int64_t integral_acc;
    int32_t prev_error;
    bool initialized;
} StovePid_t;

void StovePid_Init(StovePid_t *pid, const StovePidConfig_t *cfg);
void StovePid_Reset(StovePid_t *pid);
uint32_t StovePid_Update(StovePid_t *pid, int32_t setpoint_deci_c, int32_t measured_deci_c, uint32_t dt_ms);

#ifdef __cplusplus
}
#endif

#endif /* STOVE_PID_H */
