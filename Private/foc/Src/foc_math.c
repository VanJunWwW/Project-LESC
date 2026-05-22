#include "foc_math.h"

/**
 * @brief Clamps an integer value between a minimum and maximum.
 * @param value Pointer to the integer value to clamp.
 * @param min The minimum value to clamp to.
 * @param max The maximum value to clamp to.
 */
void math_clamp_number_int(int *value, int min, int max) {
    if (*value < min) {
        *value = min;
    } else if (*value > max) {
        *value = max;
    }
}

/**
 * @brief Fast approximation of sine function.
 * @param angle The angle in radians for which to calculate the sine.
 * @return Approximation of sine(angle).
 */
float math_fast_sin(float angle) {
    while (angle < -PI) {
        angle += 2.0f * PI;
	}
	while (angle >  PI) {
		angle -= 2.0f * PI;
	}

	float sin = 0.0f;
	if (angle < 0.0f) {
		sin = 1.273239f * angle + 0.405284f * angle * angle;
	} else {
		sin = 1.273239f * angle - 0.405284f * angle * angle;
	}
	return sin;
}

/**
 * @brief Fast approximation of cosine function.
 * @param angle The angle in radians for which to calculate the cosine.
 * @return Approximation of cosine(angle).
 */
float math_fast_cos(float angle) {
    angle += 0.5 * PI;
	while (angle < -PI) {
		angle += 2.0f * PI;
	}
	while (angle >  PI) {
		angle -= 2.0f * PI;
	}

	float cos = 0.0f;
	if (angle < 0.0f) {
		cos = 1.273239f * angle + 0.405284f * angle * angle;
	} else {
		cos = 1.273239f * angle - 0.405284f * angle * angle;
	}
	return cos;
}

/**
 * @brief First-order low-pass filter.
 * @param input The input signal.
 * @param lpf Pointer to the low-pass filter structure.
 * @return The filtered output signal.
 */
float math_lpf_first_order(float input, math_lpf_first_order_t *lpf) {
	lpf->last_output = lpf->alpha * input + (1.0f - lpf->alpha) * lpf->last_output;
	return lpf->last_output;
}

