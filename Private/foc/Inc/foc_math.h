#ifndef FOC_MATH_H__
#define FOC_MATH_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "utilities.h"
#include "datatypes.h"

/*Macros --------------------------------------------------------------------*/

/*data structures */
typedef struct{
    float alpha;  // Filter coefficient (0 < alpha < 1)
    float last_output;
    float dt;

}math_lpf_first_order_t;

typedef struct{
    float Kp;
    float Ki;
    float lpf_k; 
}math_pll_t;

/* Function prototypes -------------------------------------------------------*/
void math_clamp_number_int(int *value, int min, int max);
float math_fast_sin(float angle);
float math_fast_cos(float angle); 
float math_lpf_first_order(float input, math_lpf_first_order_t *lpf);




#ifdef __cplusplus
}
#endif

#endif /* FOC_MATH_H__ */