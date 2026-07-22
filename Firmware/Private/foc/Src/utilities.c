#include "utilities.h"

// Other utilities --------------------------------------------------------------*/

/**
 * @brief Calculate the CRC16 checksum for a given data array.
 * @param data Pointer to the data array for which the CRC16 checksum is to be calculated.
 * @param length Length of the data array in bytes.
 * @return The calculated CRC16 checksum as a uint16_t value.
 */
uint16_t utils_crc16(const uint8_t *data, size_t length){
    uint16_t crc = 0xFFFF;
    if (data == NULL) {
        return 0;
    }

    for (size_t i = 0; i < length; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

/**
 * @brief Blink the LED on the board.
 * @param swaptime Time in milliseconds for which the LED stays on/off.
 * @param times Number of times to blink the LED.
 */
void utils_blink_LED_R(int swaptime, int times) {
	for(int i = 0; i < times; i++) {
		GPIOB->BSRR = 0x00000002;  //pb1 high
		HAL_Delay(swaptime);
		GPIOB->BSRR = 0x00020000;  //pb1 low
		HAL_Delay(swaptime);
	}
}
void utils_blink_LED_B(int swaptime, int times) {
	for(int i = 0; i < times; i++) {
		GPIOB->BSRR = 0x00000001;  //pb0 high
		HAL_Delay(swaptime);
		GPIOB->BSRR = 0x00010000;  //pb0 low
		HAL_Delay(swaptime);
	}
}

/**
 * @brief Generate a series of beeps based on the provided configuration.
 * @param beep_config Pointer to an array of utils_beep_t structures defining the beep parameters.
 * @param length Number of beeps in the series.
 * @param output Pointer to a float variable where the generated beep signal will be stored.
 * @param dt Time step in seconds for each call to this function.
 * @return 1 if a beep is currently playing, 0 if all beeps have been played.
 */
uint32_t utils_beep_series(utils_beep_t *beep_config, uint32_t length, float *output, float dt){
	static uint32_t beep_series_cnt = 0;  // counter: which beep_config is currently being played
	static float beep_time = 0; // counter: how long the current beep_config has been played

	if(beep_series_cnt >= length){
		beep_series_cnt = 0; // reset counter if all beep_config have been played
		beep_time = 0; // reset time counter
		return 0; // if all beep_config have been played, return 0
	}
	beep_time += dt; // timestep in microseconds
	if(beep_time > beep_config[beep_series_cnt].duration){
		beep_time = 0;
		beep_series_cnt++; // next beep_config
	}
	if(beep_series_cnt < length){
		*output = beep_config[beep_series_cnt].Amplitude * math_fast_sin(2.0f * PI * beep_config[beep_series_cnt].freq * beep_time) + 
		0.25 * beep_config[beep_series_cnt].Amplitude * math_fast_sin(6.0f * PI * beep_config[beep_series_cnt].freq * beep_time); // 3rd harmonic
		return 1; // beep is playing
	}else{
		*output = 0;
		return 0; // beep is not playing
	}
}