#ifndef FOC_INTERFACE_H
#define FOC_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "usbd_cdc_if.h"
#include "usbd_cdc.h"
#include "foc_control.h"
#include "utilities.h"

//#define TELEMETRY_TYPE_NEXUS
#define TELEMETRY_TYPE_VOFA

typedef struct __attribute__((packed)){
    uint8_t header[2];  // header bytes 0xAA, 0x55
    uint32_t timestamp;
    uint16_t length;
    float data[60];
    uint32_t sequence;
    uint16_t flag;
    uint16_t crc;
} interface_telemetry_t;  //Nexus

typedef struct __attribute__((packed)){
    float data[60];
    uint8_t tail[4];
} interface_telemetry_vofa_t;  //VOFA: JustFloat

extern USBD_HandleTypeDef hUsbDeviceFS;
extern volatile uint8_t writr_buffer_index;
extern volatile uint8_t read_buffer_index;

void Interface_TelemetryUpdate(void);
void USB_Process(void);

#ifdef __cplusplus
}
#endif

#endif /* FOC_INTERFACE_H */