#ifndef SW_SPI_H
#define SW_SPI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* Macros --------------------------------------------------------------------*/
typedef struct{
    GPIO_TypeDef* port;
    uint32_t cs_pin;
    uint32_t sclk_pin;
    uint32_t miso_pin;
	uint32_t mosi_pin;
}sw_spi_pin;

#define spi_pin_set(port,pin)      port->BSRR = pin
#define spi_pin_reset(port,pin)    port->BSRR = (pin << 16)
#define spi_miso_get(port,pin)    ((port->IDR & pin) != 0)

/* Function prototypes -------------------------------------------------------*/
void sw_spi_init(sw_spi_pin *spi);
uint8_t sw_spi_exchange_8bit(sw_spi_pin *spi, uint8_t tx_data);
uint16_t sw_spi_exchange_16bit(sw_spi_pin *spi, uint16_t tx_data);
void sw_spi_transfer_8bit(sw_spi_pin *spi, uint8_t *tx_data, uint8_t *rx_data, uint16_t size);
void sw_spi_transfer_16bit(sw_spi_pin *spi, uint16_t *tx_data, uint16_t *rx_data, uint16_t size);



#ifdef __cplusplus
}
#endif

#endif /* SW_SPI_H */