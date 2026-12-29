#ifndef CONF_LESC_V101_H_
#define CONF_LESC_V101_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "adc.h"
#include "tim.h"
#include "spi.h"

/* ---------- Peripherals Choose ---------- */
#define LESC_HW_NAME  "LESC_v101"

#define MCU_TYPE      "STM32G431"
#define DRIVER_TYPE   "DRV8323SR"
#define ENCODER_TYPE  "MA732GQ"



/* ---------- Component parameters ---------- */
#define V_ref                3.30

#define VISNS_R1             39000.0
#define VISNS_R2             2200.0
//#define GET_VIN()            ((V_ref / 4095.0) * (float)ADC_Value[ADC_IND_VIN_SENS] * ((VISNS_R1 + VISNS_R2) / VISNS_R2))

#define CURRENT_AMP_GAIN     20.0
#define CURRENT_SHUNT_RES    0.002



/* ---------- FootPrint  ---------- */
#define PWM_CCR_A TIM1->CCR3
#define PWM_CCR_B TIM1->CCR2
#define PWM_CCR_C TIM1->CCR1

#define FOC_Ts               5e-5f  // 20kHz
#define SPEED_LOOP_Ts        5e-4f  // 2kHz

#ifdef __cplusplus
}
#endif

#endif /* CONF_LESC_V101_H_ */

