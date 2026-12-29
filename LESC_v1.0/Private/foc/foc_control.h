#ifndef FOC_CONTROL_H
#define FOC_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "adc.h"
#include "tim.h"
#include "math.h"
#include "datatypes.h"
#include "utilities.h"
#include "foc_math.h"
#include "foc_interface.h"
#include "drv8323.h"

/* Data structures ---------------------------------------------------------*/
typedef struct{
    //Voltage 
    float va;
    float vb;
    float vc;
    float valpha;
    float valpha_mod;
    float valpha_mod_measured;
    float valpha_mod_filter;
    float vbeta;
    float vbeta_mod;
    float vbeta_mod_measured;
    float vbeta_mod_filter;
    float vd;
    float vd_mod;
    float vq;
    float vq_mod;
    float vq_mod_filter;
    float vbus;

    //Current
    float ia;
    float ib;
    float ic;
    float ialpha;
    float ibeta;
    float id;
    float id_filter;
    float iq;
    float iq_filter;
    float ibus;
    float iabs;
    float iabs_filter;

    //angle and speed
    uint32_t sector_next;
    uint16_t theta_encoder_raw;  //angle source: encoder
    float theta_virtual;  //angle source: virtual angle
    float theta_observer;  //angle source: observer
    float theta_now;
    float theta_park;
    float theta_invpark;
    float theta_park_sin;
    float theta_park_cos;
    float theta_invpark_sin;
    float theta_invpark_cos;
    float omega_est;
    float omega_est_filter;
    float omega_virtual;
    
    //adc compensation
    float adc1_ia_offset;
    float adc1_ib_offset;
    float adc2_ib_offset;
    float adc2_ic_offset;

    //others
    uint16_t adc1_buffer[4];
    uint16_t adc2_buffer[2];

}mc_state_t;
extern mc_state_t motor_state;

typedef struct{
    // current loop
    float foc_current_Kp;
    float foc_current_Ki;
    float foc_current_tc;
    float id_target;
    float iq_target;

    // speed loop
    float foc_speed_Kp;
    float foc_speed_Ki;
    float foc_speed_Kd;
    float omega_target;
    float omega_slope;
    float omega_min;
    float omega_max;

    // position loop
    float foc_position_Kp;
    float foc_position_Ki;
    float foc_position_Kd;
    float position_target;

    // Current-Frequency(I/F) control
    float if_current;
    float if_omega;

    // encoder callibration
    float encoder_callibration_current;
    float encoder_offset;
    uint8_t encoder_inverted;
    uint8_t encoder_ratio;

    float max_duty;      // max space vector magnitude limit
    float max_duty_mos;  // MOS duty cycle must be below this threshold for accurate current sampling

}mc_config_t;
extern mc_config_t motor_config;

typedef struct{
    float Ls;
    float Lq_Ld;
    float Rs;     // Phase resistance
    float Psi_f;  // flux linkage
    uint8_t pole_pairs;
}mc_motor_param_t;
extern mc_motor_param_t motor_params;

typedef struct{
    mc_state_t *motor_state;
    mc_config_t *motor_config;
    mc_motor_param_t *motor_params;
}mc_all_params_t;
extern mc_all_params_t motor;

extern volatile uint32_t micros_cnt;
extern uint32_t tim5cnt[10][2];
extern uint32_t timegap[10];

/* Function prototypes -------------------------------------------------------*/
void FOC_Init(void);
void FOC_PWMStart(void);
void FOC_PWMStop(void);

fault_state_e FOC_CallibrateCurrentSensors(mc_state_t *motor_state);
fault_state_e FOC_CallibrateEncoder(mc_state_t *motor_state);

void FOC_CurrentControl(mc_all_params_t *motor, float dt);
void FOC_SpeedControl(mc_all_params_t *motor, float dt);
void FOC_PositionControl(mc_all_params_t *motor, float dt);

//void foc_measure_Resistance();
//void foc_measure_Inductance();
//void foc_measure_FluxLinkage();

uint16_t FOC_SVPWM(float u_alpha,float u_beta,float max_mod, uint32_t CCR_max);


#ifdef __cplusplus
}
#endif

#endif /* FOC_CONTROL_H */