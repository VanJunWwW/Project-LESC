#ifndef SW_I2C_H
#define SW_I2C_H

#include "main.h"

typedef struct {
    GPIO_TypeDef* port;
    uint16_t scl_pin;
    uint16_t sda_pin;
    uint32_t delay_us;
} sw_i2c_pin;

#define i2c_pin_set(port, pin)    (port->BSRR = (uint32_t)pin)
#define i2c_pin_reset(port, pin)  (port->BSRR = (uint32_t)pin << 16)
#define i2c_sda_get(port,pin)    ((port->IDR & pin) != 0)

static void sw_i2c_delay(sw_i2c_pin *i2c);
void sw_i2c_start(sw_i2c_pin *i2c);
void sw_i2c_stop(sw_i2c_pin *i2c);
void sw_i2c_send_byte(sw_i2c_pin *i2c, uint8_t data);
uint8_t sw_i2c_read_byte(sw_i2c_pin *i2c, uint8_t ack);
uint8_t sw_i2c_wait_ack(sw_i2c_pin *i2c);

void sw_i2c_write_reg(sw_i2c_pin *i2c, uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);
void sw_i2c_read_reg(sw_i2c_pin *i2c, uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len);


#endif /* SW_I2C_H */