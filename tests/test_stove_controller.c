#include <assert.h>
#include <stdio.h>
#include "stove_controller.h"

int main(void)
{
    StoveController_t ctrl;
    StovePidConfig_t pid_cfg = {
        .kp_milli = 2000,
        .ki_milli = 100,
        .kd_milli = 50,
        .out_min = 0,
        .out_max = 1000
    };
    StoveSafetyConfig_t safety_cfg = {
        .max_temp_deci_c = 6500,
        .min_valid_deci_c = -200,
        .max_valid_deci_c = 8500,
        .zcd_timeout_ms = 100U
    };
    int32_t temps[TRIAC_NUM_ZONES] = { 250, 250 };
    bool gates[TRIAC_NUM_ZONES] = { false, false };
    uint32_t i;

    /* 1. Manual power + ZCD stepping */
    StoveController_Init(&ctrl, &pid_cfg, &safety_cfg);
    StoveController_SetManualPower(&ctrl, TRIAC_ZONE_INSIDE, 500U);
    StoveController_TickControl(&ctrl, temps, 20U);
    assert(TriacModulator_GetPower(&ctrl.triac, TRIAC_ZONE_INSIDE) == 500U);

    for (i = 0U; i < 20U; i++) {
        StoveController_OnZcdIsr(&ctrl, gates);
    }
    assert(ctrl.triac.channels[TRIAC_ZONE_INSIDE].cycles_fired == 5U);

    /* 2. PID mode convergence */
    StoveController_SetTargetTemp(&ctrl, TRIAC_ZONE_OUTSIDE, 2000);
    StoveController_TickControl(&ctrl, temps, 50U);
    assert(TriacModulator_GetPower(&ctrl.triac, TRIAC_ZONE_OUTSIDE) > 0U);

    /* 3. Over-temperature fault cuts power immediately */
    temps[TRIAC_ZONE_INSIDE] = 6600;
    StoveController_TickControl(&ctrl, temps, 20U);
    assert(ctrl.zones[TRIAC_ZONE_INSIDE].mode == STOVE_MODE_FAULT);
    assert(TriacModulator_GetPower(&ctrl.triac, TRIAC_ZONE_INSIDE) == 0U);
    assert(ctrl.triac.is_enabled == false);

    StoveController_OnZcdIsr(&ctrl, gates);
    assert(gates[TRIAC_ZONE_INSIDE] == false);
    assert(gates[TRIAC_ZONE_OUTSIDE] == false);

    /* 4. ZCD timeout watchdog triggers fault */
    StoveController_Init(&ctrl, &pid_cfg, &safety_cfg);
    temps[TRIAC_ZONE_INSIDE] = 250;
    temps[TRIAC_ZONE_OUTSIDE] = 250;
    StoveController_SetManualPower(&ctrl, TRIAC_ZONE_INSIDE, 800U);
    StoveController_TickControl(&ctrl, temps, 150U);
    assert(ctrl.zones[TRIAC_ZONE_INSIDE].mode == STOVE_MODE_FAULT);
    assert((ctrl.zones[TRIAC_ZONE_INSIDE].safety.latched_faults & STOVE_FAULT_ZCD_TIMEOUT) != 0U);

    printf("[PASS] smart-infared-stove controller, PID, safety interlocks, and triac_core integration verified.\n");
    return 0;
}
