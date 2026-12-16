#include "stove_safety.h"

void StoveSafety_Init(StoveSafety_t *safety, const StoveSafetyConfig_t *cfg)
{
    if (!safety || !cfg) {
        return;
    }
    safety->cfg = *cfg;
    safety->latched_faults = STOVE_FAULT_NONE;
    safety->ms_since_last_zcd = 0U;
}

void StoveSafety_FeedZcd(StoveSafety_t *safety)
{
    if (!safety) {
        return;
    }
    safety->ms_since_last_zcd = 0U;
}

uint32_t StoveSafety_Evaluate(StoveSafety_t *safety, int32_t temp_deci_c, uint32_t dt_ms)
{
    if (!safety) {
        return STOVE_FAULT_SENSOR_OPEN;
    }

    safety->ms_since_last_zcd += dt_ms;
    if (safety->ms_since_last_zcd > safety->cfg.zcd_timeout_ms) {
        safety->latched_faults |= STOVE_FAULT_ZCD_TIMEOUT;
    }

    if (temp_deci_c < safety->cfg.min_valid_deci_c) {
        safety->latched_faults |= STOVE_FAULT_SENSOR_OPEN;
    } else if (temp_deci_c > safety->cfg.max_valid_deci_c) {
        safety->latched_faults |= STOVE_FAULT_SENSOR_SHORT;
    } else if (temp_deci_c >= safety->cfg.max_temp_deci_c) {
        safety->latched_faults |= STOVE_FAULT_OVERTEMP;
    }

    return safety->latched_faults;
}

bool StoveSafety_IsSafe(const StoveSafety_t *safety)
{
    if (!safety) {
        return false;
    }
    return safety->latched_faults == STOVE_FAULT_NONE;
}

bool StoveSafety_ClearLatch(StoveSafety_t *safety, int32_t temp_deci_c)
{
    if (!safety) {
        return false;
    }
    if (temp_deci_c < safety->cfg.min_valid_deci_c ||
        temp_deci_c > safety->cfg.max_valid_deci_c ||
        temp_deci_c >= safety->cfg.max_temp_deci_c) {
        return false;
    }
    safety->latched_faults = STOVE_FAULT_NONE;
    safety->ms_since_last_zcd = 0U;
    return true;
}
