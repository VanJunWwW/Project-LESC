#include "sw_i2c.h"

static void sw_i2c_delay(sw_i2c_pin *i2c) {
    for(volatile uint32_t i = 0; i < i2c->delay_us; i++) {
        __NOP(); 
    }
}

void sw_i2c_start(sw_i2c_pin *i2c) {
    i2c_pin_set(i2c->port, i2c->sda_pin);
    i2c_pin_set(i2c->port, i2c->scl_pin);
    sw_i2c_delay(i2c);
    i2c_pin_reset(i2c->port, i2c->sda_pin);
    sw_i2c_delay(i2c);
    i2c_pin_reset(i2c->port, i2c->scl_pin);
}

void sw_i2c_stop(sw_i2c_pin *i2c) {
    i2c_pin_reset(i2c->port, i2c->sda_pin);
    sw_i2c_delay(i2c);
    i2c_pin_set(i2c->port, i2c->scl_pin);
    sw_i2c_delay(i2c);
    i2c_pin_set(i2c->port, i2c->sda_pin);
    sw_i2c_delay(i2c);
}

uint8_t sw_i2c_wait_ack(sw_i2c_pin *i2c) {
    uint8_t retry = 0;
    i2c_pin_set(i2c->port, i2c->sda_pin);
    sw_i2c_delay(i2c);
    i2c_pin_set(i2c->port, i2c->scl_pin);
    sw_i2c_delay(i2c);
    while(i2c_sda_get(i2c->port, i2c->sda_pin)) {
        if(++retry > 250) { sw_i2c_stop(i2c); return 1; }
    }
    i2c_pin_reset(i2c->port, i2c->scl_pin);
    return 0;
}

void sw_i2c_send_byte(sw_i2c_pin *i2c, uint8_t data) {
    for(int i = 0; i < 8; i++) {
        if(data & 0x80) i2c_pin_set(i2c->port, i2c->sda_pin);
        else i2c_pin_reset(i2c->port, i2c->sda_pin);
        
        data <<= 1;
        sw_i2c_delay(i2c);
        i2c_pin_set(i2c->port, i2c->scl_pin);
        sw_i2c_delay(i2c);
        i2c_pin_reset(i2c->port, i2c->scl_pin);
    }
}

uint8_t sw_i2c_read_byte(sw_i2c_pin *i2c, uint8_t ack) {
    uint8_t data = 0;
    i2c_pin_set(i2c->port, i2c->sda_pin); 
    for(int i = 0; i < 8; i++) {
        data <<= 1;
        i2c_pin_set(i2c->port, i2c->scl_pin);
        sw_i2c_delay(i2c);
        if(i2c_sda_get(i2c->port, i2c->sda_pin)) data |= 0x01;
        i2c_pin_reset(i2c->port, i2c->scl_pin);
        sw_i2c_delay(i2c);
    }
    // 
    if(ack) i2c_pin_reset(i2c->port, i2c->sda_pin);
    else i2c_pin_set(i2c->port, i2c->sda_pin);

    i2c_pin_set(i2c->port, i2c->scl_pin);
    sw_i2c_delay(i2c);
    i2c_pin_reset(i2c->port, i2c->scl_pin);
    return data;
}

void sw_i2c_write_reg(sw_i2c_pin *i2c, uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len) {
    sw_i2c_start(i2c);
    sw_i2c_send_byte(i2c, dev_addr << 1); 
    if(sw_i2c_wait_ack(i2c)) return;
    sw_i2c_send_byte(i2c, reg_addr);
    sw_i2c_wait_ack(i2c);
    for(uint16_t i = 0; i < len; i++) {
        sw_i2c_send_byte(i2c, data[i]);
        sw_i2c_wait_ack(i2c);
    }
    sw_i2c_stop(i2c);
}

void sw_i2c_read_reg(sw_i2c_pin *i2c, uint8_t dev_addr, uint8_t reg_addr, uint8_t *data, uint16_t len) {
    sw_i2c_start(i2c);
    sw_i2c_send_byte(i2c, dev_addr << 1);
    sw_i2c_wait_ack(i2c);
    sw_i2c_send_byte(i2c, reg_addr);
    sw_i2c_wait_ack(i2c);
    
    sw_i2c_start(i2c); // Restart
    sw_i2c_send_byte(i2c, (dev_addr << 1) | 0x01);
    sw_i2c_wait_ack(i2c);
    for(uint16_t i = 0; i < len; i++) {
        data[i] = sw_i2c_read_byte(i2c, (i == len - 1) ? 0 : 1);
    }
    sw_i2c_stop(i2c);
}