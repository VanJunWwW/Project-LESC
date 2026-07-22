#include "foc_math.h"

/**
 * @brief Calculates the space vector PWM signals
 * @param u_alpha voltage
 * @param u_beta Park transformed and normalized voltage
 * @param max_mod is the maximum modulation index (0.0 - 1.0)
 * @param CCR_max is the peak value of the PWM counter.
 * @param CCR_Aout tim1 channel1(phase_A) compare register value
 * @param CCR_Bout tim1 channel2(phase_B) compare register value
 * @param CCR_Cout tim1 channel3(phase_C) compare register value
 * @param svm_sector the sector that was calculated based on alpha and beta
 */
void foc_svpwm(float u_alpha,float u_beta,float max_mod, uint32_t CCR_max, uint32_t *CCR_Aout, uint32_t *CCR_Bout, uint32_t *CCR_Cout, uint32_t *svpwm_sector) {
    
    // Calculate the sector
    uint32_t sector;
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

    int tA, tB, tC;
    switch(sector){
    // sector 1
    case 1: {
        // Vector on-times
        int t6 = (u_alpha - ONE_BY_SQRT3 * u_beta) * CCR_max;
        int t4 = (TWO_BY_SQRT3 * u_beta) * CCR_max;
        // PWM timings
        tA = (CCR_max + t6 + t4) / 2;
        tB = tA - t6;
        tC = tB - t4;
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
    utils_clamp_number_int(&tA, 0, t_max);
    utils_clamp_number_int(&tB, 0, t_max);
    utils_clamp_number_int(&tC, 0, t_max);

    // Output results
    *CCR_Aout = tA;
    *CCR_Bout = tB;
    *CCR_Cout = tC;
    *svpwm_sector = sector;
}

