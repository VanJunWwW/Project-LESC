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
#define PI               3.1415926f
#define SQRT3            1.7320508f
#define ONE_BY_SQRT3     0.5773502f
#define TWO_BY_SQRT3     1.1547005f
#define TWO_BY_THREE     0.6666667f
#define ONE_BY_THREE     0.3333333f

#define RAD_TO_10BIT     162.9747f // 2^10 / 2pi
#define RAD_TO_16BIT     10430.378f // 2^16 / 2pi

/*Macros Functions ----------------------------------------------------------*/
#define SQ(x)            ((x) * (x))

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

extern const float math_sin_table_f[1024];

/* Function prototypes -------------------------------------------------------*/
float math_clamp_number(float value, float min, float max);
float math_fast_sin(float angle);
float math_fast_cos(float angle); 
float math_lpf_first_order(float input, math_lpf_first_order_t *lpf);

/* Inline functions ----------------------------------------------------------*/
/**
 * @brief Fast approximation of sine function using a lookup table.
 * @param angle_index The index corresponding to the angle in the lookup table (0-1023).
 * @return Approximation of sine(angle).
 */
static inline float math_fast_sin_LUT(uint16_t angle_index) {
    return math_sin_table_f[angle_index & 0x3FF];  // Wrap around using bitwise AND
}
static inline float math_fast_cos_LUT(uint16_t angle_index) {
    return math_sin_table_f[(angle_index + 256) & 0x3FF];  // Wrap around using bitwise AND
}



#ifdef __cplusplus
}
#endif

#endif /* FOC_MATH_H__ */