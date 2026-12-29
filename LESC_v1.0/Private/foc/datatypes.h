#ifndef DATATYPES_H
#define DATATYPES_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "conf_LESC_v101.h"

#define ERROR_NO_FAULT               0x0000   
#define ERROR_DRV                    (1 <<0)
#define ERROR_ENCODER                (1 <<1)

#define SENSORMODE_ENCODER           0
#define SENSORMODE_SENSORLESS        1
#define SENSORMODE_HFI               2

typedef struct{

}mc_state_flags_t;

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

#ifdef __cplusplus
}
#endif

#endif /* DATATYPES_H */