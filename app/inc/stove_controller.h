#ifndef STOVE_CONTROLLER_H
#define STOVE_CONTROLLER_H

#include <stdbool.h>
#include <stdint.h>
#include "triac_modulator.h"
#include "stove_pid.h"
#include "stove_safety.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    STOVE_MODE_OFF       = 0,
    STOVE_MODE_POWER     = 1, /* Direct permille power level (1..9 / 0..1000) */
    STOVE_MODE_TEMP_PID  = 2, /* Closed-loop temperature control via PID */
    STOVE_MODE_FAULT     = 3
} StoveMode_t;

typedef struct {
    StoveMode_t mode;
    uint32_t manual_power_permille;
    int32_t target_temp_deci_c;
    int32_t current_temp_deci_c;
    StovePid_t pid;
    StoveSafety_t safety;
} StoveZone_t;

typedef struct {
    StoveZone_t zones[TRIAC_NUM_ZONES];
    TriacDualZone_t triac;
} StoveController_t;

void StoveController_Init(StoveController_t *ctrl,
                          const StovePidConfig_t *pid_cfg,
                          const StoveSafetyConfig_t *safety_cfg);

void StoveController_SetManualPower(StoveController_t *ctrl, uint8_t zone_idx, uint32_t power_permille);
void StoveController_SetTargetTemp(StoveController_t *ctrl, uint8_t zone_idx, int32_t target_deci_c);
void StoveController_TurnOff(StoveController_t *ctrl, uint8_t zone_idx);

void StoveController_TickControl(StoveController_t *ctrl,
                                 const int32_t temps_deci_c[TRIAC_NUM_ZONES],
                                 uint32_t dt_ms);

void StoveController_OnZcdIsr(StoveController_t *ctrl, bool gate_out[TRIAC_NUM_ZONES]);

#ifdef __cplusplus
}
#endif

#endif /* STOVE_CONTROLLER_H */
