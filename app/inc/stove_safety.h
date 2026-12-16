#ifndef STOVE_SAFETY_H
#define STOVE_SAFETY_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    STOVE_FAULT_NONE        = 0,
    STOVE_FAULT_OVERTEMP    = (1U << 0),
    STOVE_FAULT_SENSOR_OPEN = (1U << 1),
    STOVE_FAULT_SENSOR_SHORT = (1U << 2),
    STOVE_FAULT_ZCD_TIMEOUT = (1U << 3),
    STOVE_FAULT_THERMAL_RUNAWAY = (1U << 4)
} StoveFaultFlags_t;

typedef struct {
    int32_t max_temp_deci_c;      /* e.g. 6500 = 650.0 C glass/coil limit */
    int32_t min_valid_deci_c;     /* e.g. -200 = -20.0 C (open NTC check) */
    int32_t max_valid_deci_c;     /* e.g. 8500 = 850.0 C (shorted sensor check) */
    uint32_t zcd_timeout_ms;      /* e.g. 100 ms without ZCD edge */
} StoveSafetyConfig_t;

typedef struct {
    StoveSafetyConfig_t cfg;
    uint32_t latched_faults;
    uint32_t ms_since_last_zcd;
} StoveSafety_t;

void StoveSafety_Init(StoveSafety_t *safety, const StoveSafetyConfig_t *cfg);
void StoveSafety_FeedZcd(StoveSafety_t *safety);
uint32_t StoveSafety_Evaluate(StoveSafety_t *safety, int32_t temp_deci_c, uint32_t dt_ms);
bool StoveSafety_IsSafe(const StoveSafety_t *safety);
bool StoveSafety_ClearLatch(StoveSafety_t *safety, int32_t temp_deci_c);

#ifdef __cplusplus
}
#endif

#endif /* STOVE_SAFETY_H */
