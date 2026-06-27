#include "foc_interface.h"

interface_telemetry_t interface_telemetry = {0};

void interface_telemetry_update(void){
    float data[30];

    data[0] = ADC1->JDR1;  // raw ADC value for debugging
	  data[1] = ADC2->JDR1;  // raw ADC value for debugging
	  data[2] = ADC3->JDR1;  // raw ADC value for debugging
	  data[3] = motor_state.ia;
	  data[4] = motor_state.ib;
	  data[5] = motor_state.ic;
	  data[6] = motor_state.va;
	  data[7] = motor_state.vb;
	  data[8] = motor_state.vc;
	  data[9] = motor_state.vbus;

  	data[10] = motor_state.theta_now;
	  data[11] = motor_state.theta_park;
	  data[12] = motor_state.theta_invpark;
	  data[13] = motor_state.omega_est_filter; // * 9.5493f;  // convert to erpm
	  data[14] = motor_state.id;
	  data[15] = motor_state.iq;
	  data[16] = motor_state.vd;
	  data[17] = motor_state.vq;
	  data[18] = timegap[0];
	  data[19] = timegap[1];

  	data[20] = TIM1->CCR1;
  	data[21] = TIM1->CCR2;
  	data[22] = TIM1->CCR3;
  	data[23] = motor_state.encoder_offset;
  	data[24] = motor_state.theta_park_sin;
  	data[25] = motor_state.theta_park_cos;
  	data[26] = motor_state.ialpha;
  	data[27] = motor_state.ibeta;
  	data[28] = motor_state.valpha;
  	data[29] = motor_state.vbeta;
}

void Start_Task_USB(void *argument){
    
    TickType_t last_wake_time = xTaskGetTickCount();
    char msg[] = "Hello from FreeRTOS!\r\n";

    for(;;){
        CDC_Transmit_FS((uint8_t*)msg, sizeof(msg) - 1);
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(2));
    }
}