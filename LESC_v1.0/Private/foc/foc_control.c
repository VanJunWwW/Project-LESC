#include "foc_control.h"

// Params
mc_state_t motor_state = {
    .adc1_ia_offset = 2048.0f,
    .adc1_ib_offset = 2048.0f,
    .adc2_ib_offset = 2048.0f,
    .adc2_ic_offset = 2048.0f
};

mc_config_t motor_config = {
    .foc_current_Kp = 0.0f,
    .foc_current_Ki = 0.0f,
    .foc_current_tc = 0.0005f,

    .foc_speed_Kp = 0.2f,
    .foc_speed_Ki = 1.0f,
    .foc_speed_Kd = 0.0f,
    .omega_slope = 2000.0f,
    .omega_max = 3000.0f,
    .omega_min = -3000.0f,

    .foc_position_Kp = 0.0f,
    .foc_position_Ki = 0.0f,
    .foc_position_Kd = 0.0f,

    .max_duty = 0.98f,
    .max_duty_mos = 0.95f
};

mc_motor_param_t motor_params = {
    .Ls = 4.26e-6f,           // Ls = 4.26uH
    .Lq_Ld = 1e-6f,           // Lq-Ld = 1.0uH;
    .Rs = 1.133e-2f,          // Rs = 11.33mOhm
    .Psi_f = 9.03e-4f,        // Psi_f = 0.903mWb
    .pole_pairs = 14
}; //Tmotor AT5220 

mc_all_params_t motor ={
    .motor_state = &motor_state,
    .motor_config = &motor_config,
    .motor_params = &motor_params
};

// Prompt sound series
utils_beep_t startup_beeps[BEEP_SERIES_LENTH] = {
	{523, 0.1, 25}, // C5
    {587, 0.1, 25}, // D5
    {784, 0.1, 25},  // G5
    {1047, 0.25, 25}  // C6
};
utils_beep_t error_beeps[BEEP_SERIES_LENTH] = {
    {784, 0.2, 25},  // G5
    {587, 0.2, 25},  // E5
    {784, 1.0, 0},
};

// filters
math_pll_t encoder_pll = {
    .Kp = 1200.0f,
    .Ki = 400000.0f,
    .lpf_k = 0.06f
};

// state flags
system_state_e system_state;
fault_state_e fault_state;
state_flags_t state_flags;
cc_decoupling_mode_e foc_cc_decoupling_mode = CC_DECOUPLING_CROSS_BEMF;
current_sampling_combination_e current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AB;
current_calibration_mode_e current_calibration_mode = CURRENT_CALIBRATION_MODE_DYNAMIC_SEQUENTIAL;
angle_source_e angle_source = ANGLE_SOURCE_ENCODER;

// variables
volatile uint32_t micros_cnt;
uint32_t tim5cnt[10][2];
uint32_t timegap[10];

/**
 * @brief Initializes the FOC control
 */
void FOC_Init(void){
    system_state = SYS_STATE_INIT;
    fault_state = FAULT_NONE;

	float current_bw = 1.0 / (motor_config.foc_current_tc);
	motor_config.foc_current_Kp = motor_params.Ls * current_bw;
	motor_config.foc_current_Ki = motor_params.Rs * current_bw;

    // timer init
    HAL_TIM_Base_Start_IT(&htim2);  // 1MHz Global Timebase
    HAL_TIM_Base_Start_IT(&htim1);  // 20kHz TIM1 update interrupt for angle estimation
	HAL_TIM_OC_Start(&htim1, TIM_CHANNEL_4);
    
    // peripheral init
	Drv8323_Init(&hspi3);

    // adc init
    MODIFY_REG(ADC1->SMPR1,ADC_SMPR1_SMP2,ADC_SAMPLETIME_12CYCLES_5 << ADC_SMPR1_SMP2_Pos);  // set ADC1 channel 2 (ib) sample time to 12.5 cycles
    MODIFY_REG(ADC2->SMPR1,ADC_SMPR1_SMP1,ADC_SAMPLETIME_12CYCLES_5 << ADC_SMPR1_SMP1_Pos);  // set ADC2 channel 1 (ic) sample time to 12.5 cycles
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)motor_state.adc1_buffer, 4);
    HAL_ADC_Start_DMA(&hadc2, (uint32_t*)motor_state.adc2_buffer, 2);
    HAL_ADCEx_InjectedStart_IT(&hadc1);  // 20kHz foc calculation interrupt
    /*----------------------------------------------------------/
    /        byte0        byte1        byte2        byte3       /
    /                                                           /
    /adc1    temp         vbsns        vcsns        vref        /
    /                                                           /
    /adc2    vasns        visns          \           \          /
    /----------------------------------------------------------*/

    //system_state = SYS_STATE_TEST;
    system_state = SYS_STATE_CALIBRATE;
    
}

/**
 * @brief FOC is computed in the ADC injected completion interrupt, using the angle estimated from the
 * last TIM1 overflow interrupt to finish the calculation and update the duty cycle.
 * @param hadc ADC handle
 */
void HAL_ADCEx_InjectedConvCpltCallback(ADC_HandleTypeDef *hadc){
    if (hadc->Instance == ADC1) {
        tim5cnt[0][0] = TIM2->CNT;
        static uint32_t speed_calc_cnt = 0;
        static uint32_t telemetry_update_cnt = 0;

        switch(current_sampling_combination){
            case CURRENT_SAMPLING_COMBINATION_AB:
                motor_state.ia = ((float)ADC1->JDR1 - motor_state.adc1_ia_offset) * 0.020325f;
                motor_state.ib = ((float)ADC2->JDR1 - motor_state.adc2_ib_offset) * 0.020325f;
                motor_state.ic = -motor_state.ia - motor_state.ib;
                break;
            case CURRENT_SAMPLING_COMBINATION_AC:
                motor_state.ia = ((float)ADC1->JDR1 - motor_state.adc1_ia_offset) * 0.020325f;
                motor_state.ic = ((float)ADC2->JDR1 - motor_state.adc2_ic_offset) * 0.020325f;
                motor_state.ib = -motor_state.ia - motor_state.ic;
                break;
            case CURRENT_SAMPLING_COMBINATION_BC:
                motor_state.ib = ((float)ADC1->JDR1 - motor_state.adc1_ib_offset) * 0.020325f;
                motor_state.ic = ((float)ADC2->JDR1 - motor_state.adc2_ic_offset) * 0.020325f;
                motor_state.ia = -motor_state.ib - motor_state.ic;
                break;
            default:
                break;
        }
        motor_state.va = (float)motor_state.adc2_buffer[0] * 0.015092f;
        motor_state.vb = (float)motor_state.adc1_buffer[1] * 0.015092f;
        motor_state.vc = (float)motor_state.adc1_buffer[2] * 0.015092f;
        motor_state.vbus = (float)motor_state.adc2_buffer[1] * 0.015092f;

        switch (system_state){
            case SYS_STATE_IDLE:
                break;

            case SYS_STATE_RUN:
                speed_calc_cnt ++;
                if(speed_calc_cnt >= 10){
                    speed_calc_cnt = 0;
                    FOC_SpeedControl(&motor, SPEED_LOOP_Ts);
                }
                FOC_CurrentControl(&motor, FOC_Ts);
                break;

            case SYS_STATE_CALIBRATE:
                if(state_flags.CURRENT_SENSOR_CALIBRATED == 0){
                    fault_state = FOC_CallibrateCurrentSensors(&motor_state);
                }
                if(state_flags.CURRENT_SENSOR_CALIBRATED == 1){
                    system_state = SYS_STATE_TEST;
                }
                break;
            case SYS_STATE_TEST:
                FOC_PWMStart();
                FOC_SVPWM(0.0f, 0.0f, motor_config.max_duty_mos, 4250);
                break;
            case SYS_STATE_INIT:
                break;
            case SYS_STATE_ERROR:
                FOC_PWMStop();
                break;
            case SYS_STATE_FATALERROR:
                FOC_PWMStop();
                break;
            default:
                break;
        }

        // update telemetry
        telemetry_update_cnt ++;
        if(telemetry_update_cnt >= 20){  // 1kHz telemetry update
            telemetry_update_cnt = 0;
            Interface_TelemetryUpdate();
        }
        // CPU load measurement
        tim5cnt[0][1] = TIM2->CNT;
        timegap[0] = tim5cnt[0][1] - tim5cnt[0][0];
    }
}

/**
 * @brief The TIM1 update interrupt uses sampled data from the ADC injected completion interrupt to estimate the angle with a PLL.
 * The ADC injected sampling completion interrupt and the Timer 1 update interrupt together from a complete foc cycle.
 * @param htim Timer handle
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if (htim->Instance == TIM1){  // 20kHz TIM1 update interrupt for PLL angle estimation
        tim5cnt[1][0] = TIM2->CNT;
        uint16_t enc_tx_data = 0x0000;
        GPIOC->BSRR = (uint32_t)GPIO_PIN_4 << 16;  // Set CS low
        HAL_SPI_TransmitReceive(&hspi1, (uint8_t*)&enc_tx_data, (uint8_t*)&motor_state.theta_encoder_raw, 1, 1);  // read encoder data
        GPIOC->BSRR = GPIO_PIN_4;  // Set CS high

        switch(angle_source){
            case ANGLE_SOURCE_ENCODER:
                motor_state.theta_now = (motor_state.theta_encoder_raw - motor_config.encoder_offset) * 9.58738e-5f * motor_params.pole_pairs;
                while(motor_state.theta_now >= 2 * PI) motor_state.theta_now -= 2 * PI;
                while(motor_state.theta_now < 0) motor_state.theta_now += 2 * PI;

                // PLL: Phase-Locked Loop for angle estimation
                float theta_err = motor_state.theta_now - motor_state.theta_park;  //PD: Sinusoidal PD
                while(theta_err >= PI) theta_err -= 2.0f * PI;
                while(theta_err < -PI) theta_err += 2.0f * PI;
            
                static float theta_err_integral = 0.0f;  //LF: Positional PI, u(k) = Kp*e(k) + Ki*sum(e)*ts
                theta_err_integral += encoder_pll.Ki * theta_err * FOC_Ts;
                if(theta_err_integral > 5000) theta_err_integral = 5000;
                if(theta_err_integral < -5000) theta_err_integral = -5000;
                motor_state.omega_est = encoder_pll.Kp * theta_err + theta_err_integral;
                UTILS_LPF_FAST(motor_state.omega_est_filter, motor_state.omega_est, encoder_pll.lpf_k);

                motor_state.theta_park = motor_state.theta_now + motor_state.omega_est_filter * FOC_Ts;  //VCO
                while(motor_state.theta_park >= 2.0f * PI) motor_state.theta_park -= 2.0f * PI;
                while(motor_state.theta_park < 0) motor_state.theta_park += 2.0f * PI;
                motor_state.theta_invpark = motor_state. theta_park + 0.5f * motor_state.omega_est_filter * FOC_Ts;
                while(motor_state.theta_invpark >= 2.0f * PI) motor_state.theta_invpark -= 2.0f * PI;
                while(motor_state.theta_invpark < 0) motor_state.theta_invpark += 2.0f * PI;
        
                //pre-calculate sin and cos for next period's Park transform
                motor_state.theta_park_sin = math_fast_sin_LUT((uint16_t)(motor_state.theta_park * RAD_TO_10BIT));
                motor_state.theta_park_cos = math_fast_cos_LUT((uint16_t)(motor_state.theta_park * RAD_TO_10BIT));
                motor_state.theta_invpark_sin = math_fast_sin_LUT((uint16_t)(motor_state.theta_invpark * RAD_TO_10BIT));
                motor_state.theta_invpark_cos = math_fast_cos_LUT((uint16_t)(motor_state.theta_invpark * RAD_TO_10BIT));
                break;

            case ANGLE_SOURCE_VIRTUAL:
                motor_state.theta_now += motor_state.omega_virtual * FOC_Ts;
                while(motor_state.theta_now >= 2 * PI) motor_state.theta_now -= 2 * PI;
                while(motor_state.theta_now < 0) motor_state.theta_now += 2 * PI;
                motor_state.theta_park = motor_state.theta_now + motor_state.omega_virtual * FOC_Ts;
                while(motor_state.theta_park >= 2.0f * PI) motor_state.theta_park -= 2.0f * PI;
                while(motor_state.theta_park < 0) motor_state.theta_park += 2.0f * PI;
                motor_state.theta_invpark = motor_state. theta_park + 0.5f * motor_state.omega_virtual * FOC_Ts;
                while(motor_state.theta_invpark >= 2.0f * PI) motor_state.theta_invpark -= 2.0f * PI;
                while(motor_state.theta_invpark < 0) motor_state.theta_invpark += 2.0f * PI;

                //pre-calculate sin and cos for next period's Park transform
                motor_state.theta_park_sin = math_fast_sin_LUT((uint16_t)(motor_state.theta_park * RAD_TO_10BIT));
                motor_state.theta_park_cos = math_fast_cos_LUT((uint16_t)(motor_state.theta_park * RAD_TO_10BIT));
                motor_state.theta_invpark_sin = math_fast_sin_LUT((uint16_t)(motor_state.theta_invpark * RAD_TO_10BIT));
                motor_state.theta_invpark_cos = math_fast_cos_LUT((uint16_t)(motor_state.theta_invpark * RAD_TO_10BIT));
                break;

            case ANGLE_SOURCE_OBSERVER:
                //太难了还不会喵
                break;

            default:
                break;
        }

        

        // CPU load measurement
        tim5cnt[1][1] = TIM2->CNT;
        timegap[1] = tim5cnt[1][1] - tim5cnt[1][0];
    }
}

/**
 * @brief foc current control loop
 * @param motor Pointer to the motor parameters
 * @param Ts Time step
 */
void FOC_CurrentControl(mc_all_params_t *motor, float Ts){
    mc_state_t *motor_state = motor->motor_state;
    mc_config_t *motor_config = motor->motor_config;
    mc_motor_param_t *motor_param = motor->motor_params;

    static float vd_integral, vq_integral;

    // Clarke transform (full clarke)
    motor_state->ialpha = ONE_BY_THREE * (2.0f * motor_state->ia - motor_state->ib - motor_state->ic);
    motor_state->ibeta = ONE_BY_SQRT3 * (motor_state->ib - motor_state->ic);

    // Park transform
    motor_state->id = motor_state->ialpha * motor_state->theta_park_cos + motor_state->ibeta * motor_state->theta_park_sin;
    motor_state->iq = - motor_state->ialpha * motor_state->theta_park_sin + motor_state->ibeta * motor_state->theta_park_cos;

    // PI controller
    float id_err = motor_config->id_target - motor_state->id;
    float iq_err = motor_config->iq_target - motor_state->iq;

    vd_integral += motor_config->foc_current_Ki * id_err * Ts;
    vq_integral += motor_config->foc_current_Ki * iq_err * Ts;

    motor_state->vd = motor_config->foc_current_Kp * id_err + vd_integral;
    motor_state->vq = motor_config->foc_current_Kp * iq_err + vq_integral;

    // Feedforward decoupling
    float vd_dec = 0;
    float vq_dec = 0;
    float bemf_dec = 0;

    UTILS_LPF_FAST(motor_state->id_filter, motor_state->id, 0.1f);
    UTILS_LPF_FAST(motor_state->iq_filter, motor_state->iq, 0.1f);

    switch(foc_cc_decoupling_mode){
        case CC_DECOUPLING_CROSS:
            vd_dec = -motor_state->iq_filter * motor_state->omega_est * motor_param->Ls;
            vq_dec = motor_state->id_filter * motor_state->omega_est * motor_param->Ls;
            break;

        case CC_DECOUPLING_BEMF:
            bemf_dec = motor_state->omega_est * motor_param->Psi_f;
            break;

        case CC_DECOUPLING_CROSS_BEMF:
            vd_dec = -motor_state->iq_filter * motor_state->omega_est * motor_param->Ls;
            vq_dec = motor_state->id_filter * motor_state->omega_est * motor_param->Ls;
            bemf_dec = motor_state->omega_est * motor_param->Psi_f;
            break;
        case CC_DECOUPLING_NONE:
            break;
        default:
            break;
    }
    
    motor_state->vd += vd_dec;
    motor_state->vq += vq_dec + bemf_dec;

    // Voltage Limiting
    float max_vector_mag = ONE_BY_SQRT3 * motor_config->max_duty * motor_state->vbus; // longest voltage space vector without overmodulation
    // d-axis priority
    if(vd_integral > max_vector_mag) vd_integral = max_vector_mag;
    if(vd_integral < -max_vector_mag) vd_integral = -max_vector_mag;
    if(motor_state->vd > max_vector_mag) motor_state->vd = max_vector_mag;  //Prevent overmodulation under current surge due to large P-term output
    if(motor_state->vd < -max_vector_mag) motor_state->vd = -max_vector_mag;

    // Allocate remaining voltage to q-axis
    float max_vq = sqrtf(SQ(max_vector_mag) - SQ(motor_state->vd));
    if(vq_integral > max_vq) vq_integral = max_vq;
    if(vq_integral < -max_vq) vq_integral = -max_vq;
    if(motor_state->vq > max_vq) motor_state->vq = max_vq;
    if(motor_state->vq < -max_vq) motor_state->vq = -max_vq;

    // saturation scaling
    float vd_vq_mag = sqrtf(motor_state->vd * motor_state->vd + motor_state->vq * motor_state->vq);
    if(vd_vq_mag > max_vector_mag){
        float scale = max_vector_mag / vd_vq_mag;
        motor_state->vd *= scale;
        motor_state->vq *= scale;
    }
    
    // normalize vd and vq
    const float norm_factor = 1.5f / motor_state->vbus;
	motor_state->vd_mod = norm_factor * motor_state->vd;
    motor_state->vq_mod = norm_factor * motor_state->vq;
    // utils_invalid_to_zero(&motor_state->vd_mod);
    UTILS_LPF_FAST(motor_state->vq_mod_filter, motor_state->vq_mod, 0.2f);

    // Current calculation
    motor_state->ibus = motor_state->valpha_mod_measured * motor_state->ialpha + motor_state->vbeta_mod_measured * motor_state->ibeta;
    motor_state->iabs = sqrtf(SQ(motor_state->ialpha) + SQ(motor_state->ibeta));
    motor_state->iabs_filter = sqrtf(SQ(motor_state->id_filter) + SQ(motor_state->iq_filter));

    // Inverse Park transform
    motor_state->valpha_mod = motor_state->vd_mod * motor_state->theta_invpark_cos - motor_state->vq_mod * motor_state->theta_invpark_sin;
    motor_state->vbeta_mod = motor_state->vd_mod * motor_state->theta_invpark_sin + motor_state->vq_mod * motor_state->theta_invpark_cos;

    // SVPWM
    motor_state->sector_next = FOC_SVPWM(motor_state->valpha_mod, motor_state->vbeta_mod, motor_config->max_duty_mos, 4250);

    //Dynamic current sampling 
    switch(motor_state->sector_next){
        case 1:
        case 6:
            if(current_sampling_combination != CURRENT_SAMPLING_COMBINATION_BC){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 2 to sample ib
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 1U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 1 to sample ic
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_BC;
            }
            break;
        case 2:
        case 3:
            if(current_sampling_combination != CURRENT_SAMPLING_COMBINATION_AC){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 3U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 3 to sample ia
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 1U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 1 to sample ic
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AC;
            }
            break;
        case 4:
        case 5:
            if(current_sampling_combination != CURRENT_SAMPLING_COMBINATION_AB){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 3U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 3 to sample ia
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 2 to sample ib
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AB;
            }
            break;
        default:
            break;
    }
    // Deadtime compensation

}

/**
 * @brief Speed control function
 * @param motor Pointer to the motor parameters
 * @param dt Time step
 */
void FOC_SpeedControl(mc_all_params_t *motor, float Ts){
    mc_state_t *motor_state = motor->motor_state;
    mc_config_t *motor_config = motor->motor_config;
    //mc_motor_param_t *motor_param = motor->motor_params;

    float speed_Kaw = 3.0f;  // Anti-windup back-calculation gain
    float omega_max_step = motor_config->omega_slope * Ts;  // Maximum allowed change in speed target per control cycle
    static float speed_integral = 0.0f;
    static float omega_ramp_now = 0.0f;

    // Speed ramping
    float omega_step = motor_config->omega_target - omega_ramp_now;
    omega_step = math_clamp_number(omega_step, -omega_max_step, omega_max_step);
    omega_ramp_now += omega_step;
    omega_ramp_now = math_clamp_number(omega_ramp_now, motor_config->omega_min, motor_config->omega_max);

    // Speed Loop PI controller with anti-windup
    float speed_err = omega_ramp_now - motor_state->omega_est_filter;
    float iq_unsat = motor_config->foc_speed_Kp * speed_err + speed_integral;
    float iq_sat = math_clamp_number(iq_unsat, -20.0f, 20.0f);
    speed_integral += motor_config->foc_speed_Ki * speed_err * Ts + speed_Kaw * (iq_sat - iq_unsat) * Ts;
    speed_integral = math_clamp_number(speed_integral, -15.0f, 15.0f);

    motor_config->iq_target = iq_sat;
}

/**
 * @brief Position control function
 * @param motor Pointer to the motor parameters
 * @param Ts Time step
 */
void FOC_PositionControl(mc_all_params_t *motor, float Ts){

}

/**
 * @brief Current-Frequency (I/F) control function
 * @param motor Pointer to the motor parameters
 * @param Ts Time step
 */
void FOC_IFControl(mc_all_params_t *motor, float Ts){

}


/**
 * @brief Calculates the space vector PWM signals
 * @param u_alpha normalized voltage
 * @param u_beta Park transformed and normalized voltage
 * @param max_mod is the maximum modulation index (0.0 - 1.0)
 * @param CCR_max is the peak value of the PWM counter.
 */
uint16_t FOC_SVPWM(float u_alpha,float u_beta,float max_mod, uint32_t CCR_max) {
    // Calculate the sector
    uint16_t sector;
    if(u_beta >=0){
        if(u_alpha >=0){
            if(ONE_BY_SQRT3 * u_beta > u_alpha){
                sector = 2;
            } else {
                sector = 1;
            }
        } else {
            if(-ONE_BY_SQRT3 * u_beta > u_alpha){
                sector = 3;
            } else {
                sector = 2;
            }
        }
    }else{
        if(u_alpha >=0){
            if(-ONE_BY_SQRT3 * u_beta > u_alpha){
                sector = 5;
            } else {
                sector = 6;
            }
        } else {
            if(ONE_BY_SQRT3 * u_beta > u_alpha){
                sector = 4;
            } else {
                sector = 5;
            }
        }
    }

    int16_t tA, tB, tC;
    switch(sector){
    // sector 1
    case 1: {
        // Vector on-times
        int t4 = (u_alpha - ONE_BY_SQRT3 * u_beta) * CCR_max;
        int t6 = (TWO_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tA = (CCR_max + t6 + t4) / 2;
        tB = tA - t4;
        tC = tB - t6;
        break;
    }
    // sector 2
    case 2: {
        // Vector on-times
        int t6 = (u_alpha + ONE_BY_SQRT3 * u_beta) * CCR_max;
        int t2 = (-u_alpha + ONE_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tB = (CCR_max + t6 + t2) / 2;
        tA = tB - t2;
        tC = tA - t6;
        break;
    }
    // sector 3
    case 3: {
        // Vector on-times
        int t2 = (TWO_BY_SQRT3 * u_beta) * CCR_max;
        int t3 = (-u_alpha - ONE_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tB = (CCR_max + t2 + t3) / 2;
        tC = tB - t2;
        tA = tC - t3;
        break;
    }
    // sector 4
    case 4: {
        // Vector on-times
        int t3 = (-u_alpha + ONE_BY_SQRT3 * u_beta) * CCR_max;
        int t1 = (-TWO_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tC = (CCR_max + t3 + t1) / 2;
        tB = tC - t1;
        tA = tB - t3;
        break;
    }
    // sector 5
    case 5: {
        // Vector on-times
        int t1 = (-u_alpha - ONE_BY_SQRT3 * u_beta) * CCR_max;
        int t5 = (u_alpha - ONE_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tC = (CCR_max + t1 + t5) / 2;
        tA = tC - t1;
        tB = tA - t5;
        break;
    }
    // sector 6
    case 6: {
        // Vector on-times
        int t5 = (-TWO_BY_SQRT3 * u_beta) * CCR_max;
        int t4 = (u_alpha + ONE_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tA = (CCR_max + t5 + t4) / 2;
        tC = tA - t4;
        tB = tC - t5;
        break;
    }
    }
    // Limit the maximum duty cycle to avoid overmodulation
    int t_max = CCR_max * (1.0 - (1.0 - max_mod) * 0.5);
    tA = (int16_t)math_clamp_number(tA, 0, t_max);
    tB = (int16_t)math_clamp_number(tB, 0, t_max);
    tC = (int16_t)math_clamp_number(tC, 0, t_max);

    // Output results
    PWM_CCR_A = tA;
    PWM_CCR_B = tB;
    PWM_CCR_C = tC;

    return sector;
}

/**
 * @brief Starts the PWM outputs for the FOC control
 */
void FOC_PWMStart(void){
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
    TIM1->BDTR |= TIM_BDTR_MOE;  //Main output enable
}

/**
 * @brief Stops the PWM outputs for the FOC control
 */
void FOC_PWMStop(void){
    TIM1->BDTR &= ~TIM_BDTR_MOE;  //Main output disable

    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    TIM1->CCR1 = 0;
    TIM1->CCR2 = 0;
    TIM1->CCR3 = 0;
}

/**
 * @brief callibates the current sensoors
 * @param motor_state Pointer to the motor state structure
 * @return fault_state_e Returns the fault state after calibration
*/
fault_state_e FOC_CallibrateCurrentSensors(mc_state_t *motor_state){
    static uint16_t calibration_count = 0;
    static uint32_t adc_offset_sum[4] = {0};
    const uint32_t phase_a = TIM_CCER_CC3E | TIM_CCER_CC3NE;
    const uint32_t phase_b = TIM_CCER_CC2E | TIM_CCER_CC2NE;
    const uint32_t phase_c = TIM_CCER_CC1E | TIM_CCER_CC1NE;
    const uint32_t phase_all = phase_a | phase_b | phase_c;

    calibration_count ++;
    switch(current_calibration_mode){
        case CURRENT_CALIBRATION_MODE_STATIC:
            if(calibration_count == 1){
                FOC_PWMStop();
                memset(adc_offset_sum, 0, sizeof(adc_offset_sum));  // reset adc offset sum
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 3U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 3 to sample ia
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 2 to sample ib
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AB;
            }else if(calibration_count >= 500 && calibration_count <= 1499){
                adc_offset_sum[0] += ADC1->JDR1;  // adc1_ia
                adc_offset_sum[2] += ADC2->JDR1;  // adc2_ib
            }else if(calibration_count == 1500){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 2 to sample ib
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 1U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 1 to sample ic
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_BC;
            }else if(calibration_count >= 2000 && calibration_count <= 2999){
                adc_offset_sum[1] += ADC1->JDR1;  // adc1_ib
                adc_offset_sum[3] += ADC2->JDR1;  // adc2_ic
            }else if(calibration_count == 3000){
                motor_state->adc1_ia_offset = (float)adc_offset_sum[0] / 1000.0f;
                motor_state->adc1_ib_offset = (float)adc_offset_sum[1] / 1000.0f;
                motor_state->adc2_ib_offset = (float)adc_offset_sum[2] / 1000.0f;
                motor_state->adc2_ic_offset = (float)adc_offset_sum[3] / 1000.0f;
                state_flags.CURRENT_SENSOR_CALIBRATED = 1;
                calibration_count = 0;
            }
            break;

        case CURRENT_CALIBRATION_MODE_DYNAMIC_SEQUENTIAL:
            if(calibration_count == 1){
                FOC_PWMStop();
                TIM1->CCR1 = TIM1->ARR/2;
                TIM1->CCR2 = TIM1->ARR/2;
                TIM1->CCR3 = TIM1->ARR/2;
                MODIFY_REG(TIM1->CCER, phase_all, phase_a);
                SET_BIT(TIM1->BDTR, TIM_BDTR_MOE);
                memset(adc_offset_sum, 0, sizeof(adc_offset_sum));  // reset adc offset sum
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 3U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 3 to sample ia
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 2 to sample ib
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AB;
            }else if(calibration_count >= 500 && calibration_count <= 1499){
                adc_offset_sum[0] += ADC1->JDR1;  // adc1_ia
            }else if(calibration_count == 1500){
                CLEAR_BIT(TIM1->BDTR, TIM_BDTR_MOE);
                CLEAR_BIT(TIM1->CCER, phase_all);
                MODIFY_REG(TIM1->CCER, phase_all, phase_b);
                SET_BIT(TIM1->BDTR, TIM_BDTR_MOE);
            }else if(calibration_count >= 2000 && calibration_count <= 2999){
                adc_offset_sum[2] += ADC2->JDR1;  // adc2_ib
            }else if(calibration_count == 3000){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 2 to sample ib
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 1U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 1 to sample ic
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_BC;
            }else if(calibration_count >= 3500 && calibration_count <= 4499){
                adc_offset_sum[1] += ADC1->JDR1;  // adc1_ib
            }else if(calibration_count ==4500){
                CLEAR_BIT(TIM1->BDTR, TIM_BDTR_MOE);
                CLEAR_BIT(TIM1->CCER, phase_all);
                MODIFY_REG(TIM1->CCER, phase_all, phase_c);
                SET_BIT(TIM1->BDTR, TIM_BDTR_MOE);
            }else if(calibration_count >= 5000 && calibration_count <= 5999){
                adc_offset_sum[3] += ADC2->JDR1;  // adc2_ic
            }else if(calibration_count == 6000){
                FOC_PWMStop();
                motor_state->adc1_ia_offset = (float)adc_offset_sum[0] / 1000.0f;
                motor_state->adc1_ib_offset = (float)adc_offset_sum[1] / 1000.0f;
                motor_state->adc2_ib_offset = (float)adc_offset_sum[2] / 1000.0f;
                motor_state->adc2_ic_offset = (float)adc_offset_sum[3] / 1000.0f;
                state_flags.CURRENT_SENSOR_CALIBRATED = 1;
                calibration_count = 0;
            }
            break;

        case CURRENT_CALIBRATION_MODE_DYNAMIC_SYNCHRONOUS:
            if(calibration_count == 1){
                FOC_PWMStart();
                TIM1->CCR1 = TIM1->ARR/2;
                TIM1->CCR2 = TIM1->ARR/2;
                TIM1->CCR3 = TIM1->ARR/2;
                memset(adc_offset_sum, 0, sizeof(adc_offset_sum));  // reset adc offset sum
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 3U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 3 to sample ia
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 2 to sample ib
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_AB;
            }
            else if(calibration_count >= 500 && calibration_count <= 1499){
                adc_offset_sum[0] += ADC1->JDR1;  // adc1_ia
                adc_offset_sum[2] += ADC2->JDR1;  // adc2_ib
            }else if(calibration_count == 1500){
                MODIFY_REG(ADC1->JSQR, ADC_JSQR_JSQ1, 2U << ADC_JSQR_JSQ1_Pos);  // set ADC1 injected channel 2 to sample ib
                MODIFY_REG(ADC2->JSQR, ADC_JSQR_JSQ1, 1U << ADC_JSQR_JSQ1_Pos);  // set ADC2 injected channel 1 to sample ic
                current_sampling_combination = CURRENT_SAMPLING_COMBINATION_BC;
            }else if(calibration_count >= 2000 && calibration_count <= 2999){
                adc_offset_sum[1] += ADC1->JDR1;  // adc1_ib
                adc_offset_sum[3] += ADC2->JDR1;  // adc2_ic
            }else if(calibration_count == 3000){
                FOC_PWMStop();
                motor_state->adc1_ia_offset = (float)adc_offset_sum[0] / 1000.0f;
                motor_state->adc1_ib_offset = (float)adc_offset_sum[1] / 1000.0f;
                motor_state->adc2_ib_offset = (float)adc_offset_sum[2] / 1000.0f;
                motor_state->adc2_ic_offset = (float)adc_offset_sum[3] / 1000.0f;
                state_flags.CURRENT_SENSOR_CALIBRATED = 1;
                calibration_count = 0;
            }
            break;

        default:
            break;
    }
    if(state_flags.CURRENT_SENSOR_CALIBRATED == 1){
        if(motor_state->adc1_ia_offset < 1800 || motor_state->adc1_ia_offset > 2200){
            system_state = SYS_STATE_ERROR;
            state_flags.CURRENT_SENSOR_CALIBRATED = 0;
            return FAULT_CURR_UNBALANCE_A;
        }else if(motor_state->adc1_ib_offset < 1800 || motor_state->adc1_ib_offset > 2200 || motor_state->adc2_ib_offset < 1800 || motor_state->adc2_ib_offset > 2200){
            system_state = SYS_STATE_ERROR;
            state_flags.CURRENT_SENSOR_CALIBRATED = 0;
            return FAULT_CURR_UNBALANCE_B;
        }else if(motor_state->adc2_ic_offset < 1800 || motor_state->adc2_ic_offset > 2200){
            system_state = SYS_STATE_ERROR;
            state_flags.CURRENT_SENSOR_CALIBRATED = 0;
            return FAULT_CURR_UNBALANCE_C;
        }else{
            return FAULT_NONE;
        }
    }else{
        return FAULT_NONE;
    }
}

/**
 * @brief Calibrates the encoder of the motor.
 * @param motor_state Pointer to the motor state structure.
 * @return fault_state_e Returns the fault state after calibration.
 */
fault_state_e FOC_CallibrateEncoder(mc_state_t *motor_state){
    /*
    FOC_PWMStart();
    motor_state->encoder_offset = 0.0f;  // reset encoder offset before calibration
    FOC_SVPWM(0.032f, 0.0f, 0.95f, 4200);
    HAL_Delay(500);  // wait for the motor to align
    motor_state->encoder_offset = as5047p_read_direct();
    HAL_Delay(20);  // wait for the motor to align
    motor_state->encoder_offset = as5047p_read_direct();
    FOC_SVPWM(0.0f, 0.0f, 0.95f, 4200);  // stop the motor
    FOC_PWMStop();
	*/
    return FAULT_NONE;
}