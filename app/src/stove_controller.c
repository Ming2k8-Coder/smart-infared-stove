#include "stove_controller.h"

void StoveController_Init(StoveController_t *ctrl,
                          const StovePidConfig_t *pid_cfg,
                          const StoveSafetyConfig_t *safety_cfg)
{
    uint8_t i;

    if (!ctrl || !pid_cfg || !safety_cfg) {
        return;
    }

    TriacModulator_Init(&ctrl->triac);
    TriacModulator_Enable(&ctrl->triac, true);

    for (i = 0U; i < TRIAC_NUM_ZONES; i++) {
        ctrl->zones[i].mode = STOVE_MODE_OFF;
        ctrl->zones[i].manual_power_permille = 0U;
        ctrl->zones[i].target_temp_deci_c = 0;
        ctrl->zones[i].current_temp_deci_c = 250;
        StovePid_Init(&ctrl->zones[i].pid, pid_cfg);
        StoveSafety_Init(&ctrl->zones[i].safety, safety_cfg);
    }
}

void StoveController_SetManualPower(StoveController_t *ctrl, uint8_t zone_idx, uint32_t power_permille)
{
    if (!ctrl || zone_idx >= TRIAC_NUM_ZONES) {
        return;
    }
    if (!StoveSafety_IsSafe(&ctrl->zones[zone_idx].safety)) {
        return;
    }
    if (power_permille > TRIAC_POWER_SCALE) {
        power_permille = TRIAC_POWER_SCALE;
    }
    ctrl->zones[zone_idx].mode = (power_permille == 0U) ? STOVE_MODE_OFF : STOVE_MODE_POWER;
    ctrl->zones[zone_idx].manual_power_permille = power_permille;
}

void StoveController_SetTargetTemp(StoveController_t *ctrl, uint8_t zone_idx, int32_t target_deci_c)
{
    if (!ctrl || zone_idx >= TRIAC_NUM_ZONES) {
        return;
    }
    if (!StoveSafety_IsSafe(&ctrl->zones[zone_idx].safety)) {
        return;
    }
    ctrl->zones[zone_idx].mode = STOVE_MODE_TEMP_PID;
    ctrl->zones[zone_idx].target_temp_deci_c = target_deci_c;
}

void StoveController_TurnOff(StoveController_t *ctrl, uint8_t zone_idx)
{
    if (!ctrl || zone_idx >= TRIAC_NUM_ZONES) {
        return;
    }
    ctrl->zones[zone_idx].mode = STOVE_MODE_OFF;
    ctrl->zones[zone_idx].manual_power_permille = 0U;
    StovePid_Reset(&ctrl->zones[zone_idx].pid);
    (void)TriacModulator_SetPower(&ctrl->triac, zone_idx, 0U);
}

void StoveController_TickControl(StoveController_t *ctrl,
                                 const int32_t temps_deci_c[TRIAC_NUM_ZONES],
                                 uint32_t dt_ms)
{
    uint8_t i;
    bool all_safe = true;

    if (!ctrl || !temps_deci_c) {
        return;
    }

    for (i = 0U; i < TRIAC_NUM_ZONES; i++) {
        StoveZone_t *z = &ctrl->zones[i];
        uint32_t faults;
        uint32_t power_cmd = 0U;

        z->current_temp_deci_c = temps_deci_c[i];
        faults = StoveSafety_Evaluate(&z->safety, temps_deci_c[i], dt_ms);

        if (faults != STOVE_FAULT_NONE) {
            z->mode = STOVE_MODE_FAULT;
            z->manual_power_permille = 0U;
            StovePid_Reset(&z->pid);
            (void)TriacModulator_SetPower(&ctrl->triac, i, 0U);
            all_safe = false;
            continue;
        }

        if (z->mode == STOVE_MODE_POWER) {
            power_cmd = z->manual_power_permille;
        } else if (z->mode == STOVE_MODE_TEMP_PID) {
            power_cmd = StovePid_Update(&z->pid, z->target_temp_deci_c, temps_deci_c[i], dt_ms);
        }

        (void)TriacModulator_SetPower(&ctrl->triac, i, power_cmd);
    }

    TriacModulator_Enable(&ctrl->triac, all_safe);
}

void StoveController_OnZcdIsr(StoveController_t *ctrl, bool gate_out[TRIAC_NUM_ZONES])
{
    uint8_t i;

    if (!ctrl || !gate_out) {
        return;
    }

    for (i = 0U; i < TRIAC_NUM_ZONES; i++) {
        StoveSafety_FeedZcd(&ctrl->zones[i].safety);
    }

    TriacModulator_StepZCD(&ctrl->triac, gate_out);
}
