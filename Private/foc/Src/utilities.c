#include "utilities.h"

utils_vofa_t vofa_data={
	.vofa_senddata = {0},
	.tail = {0x00, 0x00, 0x80, 0x7f}
};

extern USBD_HandleTypeDef hUsbDeviceFS;
extern mc_state_t motor_state;

extern uint32_t tim5cnt[10][2];
extern uint32_t timegap[10];

// tools --------------------------------------------------------------*/



// communication --------------------------------------------------------------*/

void vofa_Senddata(utils_vofa_t *data){
	// Prepare data to send
	static float cnt = 0;

	data->vofa_senddata[0] = ADC1->JDR1;  // raw ADC value for debugging
	data->vofa_senddata[1] = ADC2->JDR1;  // raw ADC value for debugging
	data->vofa_senddata[2] = ADC3->JDR1;  // raw ADC value for debugging
	data->vofa_senddata[3] = motor_state.ia;
	data->vofa_senddata[4] = motor_state.ib;
	data->vofa_senddata[5] = motor_state.ic;
	data->vofa_senddata[6] = motor_state.va;
	data->vofa_senddata[7] = motor_state.vb;
	data->vofa_senddata[8] = motor_state.vc;
	data->vofa_senddata[9] = motor_state.vbus;

	data->vofa_senddata[10] = motor_state.theta_now;
	data->vofa_senddata[11] = motor_state.theta_park;
	data->vofa_senddata[12] = motor_state.theta_invpark;
	data->vofa_senddata[13] = motor_state.omega_est_filter; // * 9.5493f;  // convert to erpm
	data->vofa_senddata[14] = motor_state.id;
	data->vofa_senddata[15] = motor_state.iq;
	data->vofa_senddata[16] = motor_state.vd;
	data->vofa_senddata[17] = motor_state.vq;
	data->vofa_senddata[18] = timegap[0];
	data->vofa_senddata[19] = timegap[1];

	data->vofa_senddata[20] = TIM1->CCR1;
	data->vofa_senddata[21] = TIM1->CCR2;
	data->vofa_senddata[22] = TIM1->CCR3;
	data->vofa_senddata[23] = motor_state.encoder_offset;
	data->vofa_senddata[24] = motor_state.theta_park_sin;
	data->vofa_senddata[25] = motor_state.theta_park_cos;
	data->vofa_senddata[26] = motor_state.ialpha;
	data->vofa_senddata[27] = motor_state.ibeta;
	data->vofa_senddata[28] = motor_state.valpha;
	data->vofa_senddata[29] = motor_state.vbeta;

	// Send data through USB CDC
	USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef*)hUsbDeviceFS.pClassData;
	if(hcdc->TxState == 0) {
		cnt+=0.1;
		if(cnt > 10) cnt = 0;
		CDC_Transmit_FS((uint8_t*)data, sizeof(utils_vofa_t));
	}
}

/**
 * @brief Callback function for TIM_OC_DelayElapsed, 500Hz interrupt used for sending data through VOFA+.
 * @param htim Pointer to the TIM handle.
 */
void HAL_TIM_OC_DelayElapsedCallback(TIM_HandleTypeDef *htim){
    if(htim->Instance == TIM5){
		TIM5->CCR1 += 10000;  // 100Hz interrupt
		vofa_Senddata(&vofa_data);
    }
}


// Other utilities --------------------------------------------------------------*/

void blink_LED_R(int swaptime, int times) {
	for(int i = 0; i < times; i++) {
		GPIOB->BSRR = 0x00000002;  //pb1 high
		HAL_Delay(swaptime);
		GPIOB->BSRR = 0x00020000;  //pb1 low
		HAL_Delay(swaptime);
	}
}

void blink_LED_B(int swaptime, int times) {
	for(int i = 0; i < times; i++) {
		GPIOB->BSRR = 0x00000001;  //pb0 high
		HAL_Delay(swaptime);
		GPIOB->BSRR = 0x00010000;  //pb0 low
		HAL_Delay(swaptime);
	}
}

void utils_beep(int freq, int duration_ms){
	
}