#ifndef DATATYPES_H
#define DATATYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "conf_LESC_v101.h"

#define SENSORMODE_ENCODER           0
#define SENSORMODE_SENSORLESS        1
#define SENSORMODE_HFI               2

typedef enum {
    SYS_STATE_IDLE,
    SYS_STATE_RUN,
    SYS_STATE_INIT,
    SYS_STATE_CALIBRATE,
    SYS_STATE_FATALERROR,
    SYS_STATE_ERROR,
    SYS_STATE_TEST
} system_state_e;
extern system_state_e system_state;

typedef struct{
    uint8_t CURRENT_SENSOR_CALIBRATED;
    uint8_t ENCODER_CALIBRATED;
    uint8_t RESISTANCE_MEASURED;
    uint8_t INDUCTANCE_MEASURED;
    uint8_t FLUX_LINKAGE_MEASURED;
} state_flags_t;
extern state_flags_t state_flags;

typedef enum{
    FAULT_NONE,
    // peripheral faults
    FAULT_DRV,
    FAULT_ENCODER_DISCONNECTED,
    
    // current faults
    FAULT_CURR_UNBALANCE_A,
    FAULT_CURR_UNBALANCE_B,
    FAULT_CURR_UNBALANCE_C,
    FAULT_CURR_OVERCURRENT_A,
    FAULT_CURR_OVERCURRENT_B,
    FAULT_CURR_OVERCURRENT_C,

    // voltage faults
    FAULT_OVERVOLTAGE,
    FAULT_UNDERVOLTAGE,

    // temperature faults
    FAULT_OVERTEMPERATURE

} fault_state_e;
extern fault_state_e fault_state;

typedef enum{
    CC_DECOUPLING_NONE,
    CC_DECOUPLING_CROSS,
    CC_DECOUPLING_BEMF,
    CC_DECOUPLING_CROSS_BEMF
} cc_decoupling_mode_e;

typedef enum{
    CURRENT_SAMPLING_COMBINATION_AB,
    CURRENT_SAMPLING_COMBINATION_AC,
    CURRENT_SAMPLING_COMBINATION_BC
} current_sampling_combination_e;

typedef enum{
    CURRENT_CALIBRATION_MODE_STATIC,
    CURRENT_CALIBRATION_MODE_DYNAMIC_SEQUENTIAL,
    CURRENT_CALIBRATION_MODE_DYNAMIC_SYNCHRONOUS
} current_calibration_mode_e;

typedef enum{
    ANGLE_SOURCE_ENCODER,
    ANGLE_SOURCE_VIRTUAL,
    ANGLE_SOURCE_OBSERVER
} angle_source_e;

#ifdef __cplusplus
}
#endif

#endif /* DATATYPES_H */