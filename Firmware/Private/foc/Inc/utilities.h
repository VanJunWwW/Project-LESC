#ifndef UTILITIES_H
#define UTILITIES_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usbd_cdc_if.h"
#include "usbd_cdc.h"
#include "string.h"
#include "foc_control.h"


/* macros --------------------------------------------------------------*/
#define VOFA_MAXLENTH    30
#define BEEP_SERIES_LENTH    4

/* macro functions */
#define UTILS_LPF_FAST(value,sample,alpha)     (value -= (alpha * (value - sample)))


/* Data structures ---------------------------------------------------------*/
typedef struct __attribute__((packed)){
    float vofa_senddata[VOFA_MAXLENTH];
    uint8_t tail[4];
} utils_vofa_t;

typedef struct {
    float freq;
    float duration;
    float Amplitude;
} utils_beep_t;

// Function prototypes -------------------------------------------------------*/
//communication
void vofa_Senddata(utils_vofa_t *data);

//Other utilities
uint16_t utils_crc16(const uint8_t *data, size_t length);
void utils_blink_LED_R(int swaptime, int times);
void utils_blink_LED_B(int swaptime, int times);
uint32_t utils_beep_series(utils_beep_t *beep_config, uint32_t length, float *output, float dt);

#ifdef __cplusplus
}
#endif

#endif /* UTILITIES_H */