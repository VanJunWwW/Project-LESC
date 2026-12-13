#include "as5047p.h"

sw_spi_pin as5047p_spi = {
    GPIOC,
    GPIO_PIN_8,    // CS
    GPIO_PIN_6,    // SCK
    GPIO_PIN_7,    // MISO
    0x0000,        // MOSI(No connect)
};


uint16_t as5047p_read_direct(){
    uint16_t rx_data = 0;
    
    GPIOC->BSRR = GPIO_PIN_8 << 16;
    for(uint16_t i=0; i<16; i++){
        GPIOC->BSRR = GPIO_PIN_6;
        __NOP();
        __NOP();
			  __NOP();
		   	__NOP();
    
        GPIOC->BSRR = GPIO_PIN_6 << 16;
        __NOP();
        __NOP();
			  __NOP();
			  __NOP();

        uint16_t samples = 0;
        if((GPIOC->IDR & GPIO_PIN_7) !=0) samples++;
        if((GPIOC->IDR & GPIO_PIN_7) !=0) samples++;
        if((GPIOC->IDR & GPIO_PIN_7) !=0) samples++;
        if((GPIOC->IDR & GPIO_PIN_7) !=0) samples++;
        if((GPIOC->IDR & GPIO_PIN_7) !=0) samples++;

        rx_data <<= 1;
        if(samples >= 3) rx_data |= 1;
    }
    GPIOC->BSRR = GPIO_PIN_8;
    
    if(rx_data & 0x4000 || __builtin_popcount(rx_data) % 2 == 1){//error occurs
        GPIOB->BSRR = 0x00000002;  //pb1 high
        return 0xFFFF;
    }else{
        GPIOB->BSRR = 0x00020000;
        return (rx_data) & 0x3FFF;
    }
}