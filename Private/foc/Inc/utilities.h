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
#define PI               3.1415926f
#define SQRT3            1.7320508f
#define ONE_BY_SQRT3     0.5773502f
#define TWO_BY_SQRT3     1.1547005f
#define TWO_BY_THREE     0.6666667f
#define ONE_BY_THREE     0.3333333f

#define ERPM_TO_ADD      5.236e-6f
#define VOFA_MAXLENTH    30

/* macro functions */
#define SQ(x)                                  ((x) * (x))
#define UTILS_LPF_FAST(value,sample,alpha)     (value -= (alpha * (value - sample)))


/* Data structures ---------------------------------------------------------*/
typedef struct __attribute__((packed)){
    float vofa_senddata[VOFA_MAXLENTH];
    uint8_t tail[4];
} utils_vofa_t;


// Function prototypes -------------------------------------------------------*/
//communication
void vofa_Senddata(utils_vofa_t *data);

//Other utilities
void blink_LED_R(int swaptime, int times);
void blink_LED_B(int swaptime, int times);

#ifdef __cplusplus
}
#endif

#endif /* UTILITIES_H */