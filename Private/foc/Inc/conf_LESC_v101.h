#ifndef CONF_LESC_V101_H_
#define CONF_LESC_V101_H_

#ifdef __cplusplus
extern "C" {
#endif

// Component parameters
#define V_ref                3.30

#define VISNS_R1             39000.0
#define VISNS_R2             2200.0

#define CURRENT_AMP_GAIN     20.0
#define CURRENT_SHUNT_RES    0.0005

//#define GET_VIN()            ((V_ref / 4095.0) * (float)ADC_Value[ADC_IND_VIN_SENS] * ((VISNS_R1 + VISNS_R2) / VISNS_R2))

#define POLE_PAIRS           14
#define FOC_Ts               5e-5f  // 20kHz
#define SPEED_LOOP_Ts        5e-4f  // 2kHz

#ifdef __cplusplus
}
#endif

#endif /* CONF_LESC_V101_H_ */

