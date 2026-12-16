#include "sw_spi.h"

void sw_spi_init(sw_spi_pin *spi){ 
    spi_pin_set(spi->port, spi->cs_pin);  // Set CS high
    spi_pin_reset(spi->port, spi->sclk_pin);  // Set SCLK low
    spi_pin_reset(spi->port, spi->mosi_pin);  // Set MOSI low
}

uint8_t sw_spi_exchange_8bit(sw_spi_pin *spi, uint8_t tx_data){
    uint8_t rx_data = 0;

    GPIO_TypeDef* port = (GPIO_TypeDef*)spi->port; 
    const uint32_t sclk = spi->sclk_pin;
    const uint32_t mosi = spi->mosi_pin;
    const uint32_t miso = spi->miso_pin;
    const uint32_t cs   = spi->cs_pin;

    port->BSRR = cs << 16;  // Set CS low to start communication
    for(uint8_t i = 0; i < 8; i++) {
        if(tx_data & 0x80) {
            port->BSRR = mosi;
        } else {
            port->BSRR = mosi << 16;
        }
        tx_data <<= 1;
        __NOP();
        port->BSRR = sclk;  // Set SCLK high

        __NOP(); 
        __NOP();

        port->BSRR = sclk << 16;  // Set SCLK low
        uint8_t samples = 0;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        rx_data <<= 1;
        if(samples >= 3) rx_data |= 1;
}

    port->BSRR = cs;
    return rx_data;
}

uint16_t sw_spi_exchange_16bit(sw_spi_pin *spi, uint16_t tx_data) {
    uint16_t rx_data = 0;

    GPIO_TypeDef* port = (GPIO_TypeDef*)spi->port; 
    const uint32_t sclk = spi->sclk_pin;
    const uint32_t mosi = spi->mosi_pin;
    const uint32_t miso = spi->miso_pin;
    const uint32_t cs   = spi->cs_pin;

    port->BSRR = cs << 16;
    for(uint16_t i = 0; i < 16; i++) {
        if(tx_data & 0x8000) {
            port->BSRR = mosi;
        } else {
            port->BSRR = mosi << 16;
        }
        tx_data <<= 1;
        __NOP();
        port->BSRR = sclk;

        __NOP(); 
        __NOP();

        port->BSRR = sclk << 16;
        uint16_t samples = 0;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        if(port->IDR & miso) samples++;
        rx_data <<= 1;
        if(samples >= 3) rx_data |= 1;
    }

    port->BSRR = cs;
    return rx_data;
}

void sw_spi_transfer_8bit(sw_spi_pin *spi, uint8_t *tx_data, uint8_t *rx_data, uint16_t size){
    for(int i=0; i<size; i++){
        rx_data[i] = sw_spi_exchange_8bit(spi, tx_data[i]);
    }
}

void sw_spi_transfer_16bit(sw_spi_pin *spi, uint16_t *tx_data, uint16_t *rx_data, uint16_t size){
    for(int i=0; i<size; i++){
        rx_data[i] = sw_spi_exchange_16bit(spi, tx_data[i]);
    }
}