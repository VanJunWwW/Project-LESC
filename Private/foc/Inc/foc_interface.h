#ifndef FOC_INTERFACE_H
#define FOC_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "usbd_cdc_if.h"
#include "usbd_cdc.h"
#include "foc_control.h"
#include "FreeRTOS.h"
#include "task.h"

typedef struct{
    volatile uint8_t cdc_transmit_ready;
    float telemetry_data[30];
}interface_telemetry_t;
extern interface_telemetry_t interface_telemetry;

extern USBD_HandleTypeDef hUsbDeviceFS;
extern mc_state_t motor_state;


void interface_send_telemetry(void);

#ifdef __cplusplus
}
#endif

#endif /* FOC_INTERFACE_H */