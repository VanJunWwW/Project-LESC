#include "foc_interface.h"

#ifdef TELEMETRY_TYPE_NEXUS
interface_telemetry_t interface_telemetry[2] = {0};
#elif defined TELEMETRY_TYPE_VOFA
interface_telemetry_vofa_t interface_telemetry[2] = {0};
#endif

volatile uint8_t writr_buffer_index = 0;
volatile uint8_t read_buffer_index = 1;
static volatile uint32_t telemetry_update_check_cnt;

void Interface_TelemetryUpdate(void){
	#ifdef TELEMETRY_TYPE_NEXUS
	interface_telemetry_t *telemetry = &interface_telemetry[writr_buffer_index];
	telemetry->timestamp = uwTick;
	telemetry->length = 60;
	telemetry->header[0] = 0xAA;
	telemetry->header[1] = 0x55;
	telemetry->flag = 0x0000;
	telemetry->sequence++;
	telemetry->crc = utils_crc16((uint8_t*)telemetry, sizeof(interface_telemetry_t) - sizeof(uint16_t));
	#elif defined TELEMETRY_TYPE_VOFA
	interface_telemetry_vofa_t *telemetry = &interface_telemetry[writr_buffer_index];
	telemetry->tail[0] = 0x00;
	telemetry->tail[1] = 0x00;
	telemetry->tail[2] = 0x80;
	telemetry->tail[3] = 0x7f;
	#endif

    telemetry->data[0] = ADC1->JDR3;  // raw ADC value for debugging
	telemetry->data[1] = ADC1->JDR2;  // raw ADC value for debugging
    telemetry->data[2] = ADC1->JDR1;  // raw ADC value for debugging
	telemetry->data[3] = motor_state.ia;
	telemetry->data[4] = motor_state.ib;
	telemetry->data[5] = motor_state.ic;
	telemetry->data[6] = motor_state.va;
	telemetry->data[7] = motor_state.vb;
	telemetry->data[8] = motor_state.vc;
	telemetry->data[9] = motor_state.vbus;

  	telemetry->data[10] = motor_state.theta_now;
	telemetry->data[11] = motor_state.theta_park;
	telemetry->data[12] = motor_state.theta_invpark;
	telemetry->data[13] = motor_state.omega_est_filter; // * 9.5493f;  // convert to erpm
	telemetry->data[14] = motor_state.id;
	telemetry->data[15] = motor_state.iq;
	telemetry->data[16] = motor_state.vd;
	telemetry->data[17] = motor_state.vq;
	telemetry->data[18] = timegap[0];
	telemetry->data[19] = timegap[1];

  	telemetry->data[20] = TIM1->CCR1;
  	telemetry->data[21] = TIM1->CCR2;
  	telemetry->data[22] = TIM1->CCR3;
  	telemetry->data[23] = motor_state.encoder_offset;
  	telemetry->data[24] = motor_state.theta_park_sin;
  	telemetry->data[25] = motor_state.theta_park_cos;
  	telemetry->data[26] = motor_state.ialpha;
  	telemetry->data[27] = motor_state.ibeta;
  	telemetry->data[28] = motor_state.valpha;
  	telemetry->data[29] = motor_state.vbeta;

	telemetry->data[30] = (float)motor_state.theta_raw;
  	telemetry->data[31] = 0;
  	telemetry->data[32] = 0;
  	telemetry->data[33] = 0;
  	telemetry->data[34] = 0;
  	telemetry->data[35] = 0;
  	telemetry->data[36] = 0;
  	telemetry->data[37] = 0;
  	telemetry->data[38] = 0;
  	telemetry->data[39] = 0;

	telemetry->data[40] = 0;
  	telemetry->data[41] = 0;
  	telemetry->data[42] = 0;
  	telemetry->data[43] = 0;
  	telemetry->data[44] = 0;
  	telemetry->data[45] = 0;
  	telemetry->data[46] = 0;
  	telemetry->data[47] = 0;
  	telemetry->data[48] = 0;
  	telemetry->data[49] = 0;

	telemetry->data[50] = 0;
  	telemetry->data[51] = 0;
  	telemetry->data[52] = 0;
  	telemetry->data[53] = 0;
  	telemetry->data[54] = 0;
  	telemetry->data[55] = 0;
  	telemetry->data[56] = 0;
  	telemetry->data[57] = 0;
  	telemetry->data[58] = 0;
  	telemetry->data[59] = 0;

	uint8_t temp_index = writr_buffer_index;
	writr_buffer_index = read_buffer_index;
	read_buffer_index = temp_index;
	__DMB(); telemetry_update_check_cnt++;
}

void USB_Process(void){
	#ifdef TELEMETRY_TYPE_NEXUS
	static __ALIGNED(4) interface_telemetry_t tx_frame;
	#elif defined TELEMETRY_TYPE_VOFA
	static __ALIGNED(4) interface_telemetry_vofa_t tx_frame;
	#endif
	static uint32_t last_send_ms;
	uint32_t now = HAL_GetTick();
	if (hUsbDeviceFS.dev_state != USBD_STATE_CONFIGURED || (now - last_send_ms) < 2U){
		return;
	}
	USBD_CDC_HandleTypeDef *cdc = hUsbDeviceFS.pClassData;
	if (hUsbDeviceFS.dev_state == USBD_STATE_CONFIGURED && cdc != NULL && cdc->TxState == 0U) {
		uint32_t telemetry_update_check = telemetry_update_check_cnt;
		__DMB();  // Data Memory Barrier
		memcpy(&tx_frame, &interface_telemetry[read_buffer_index], sizeof(tx_frame));
		__DMB();
		if (telemetry_update_check == telemetry_update_check_cnt && CDC_Transmit_FS((uint8_t *)&tx_frame, sizeof(tx_frame)) == USBD_OK) {
			last_send_ms = now;
		}
	}
}
