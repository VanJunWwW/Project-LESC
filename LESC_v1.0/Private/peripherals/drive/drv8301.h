#ifndef DRV8301_H
#define DRV8301_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "sw_spi.h"
#include "datatypes.h"

/* Defines --------------------------------------------------------------------*/
#define DRV8301_FAULT_FETLC_OC		(1 << 0)
#define DRV8301_FAULT_FETHC_OC		(1 << 1)
#define DRV8301_FAULT_FETLB_OC		(1 << 2)
#define DRV8301_FAULT_FETHB_OC		(1 << 3)
#define DRV8301_FAULT_FETLA_OC		(1 << 4)
#define DRV8301_FAULT_FETHA_OC		(1 << 5)
#define DRV8301_FAULT_OTW			(1 << 6)
#define DRV8301_FAULT_OTSD			(1 << 7)
#define DRV8301_FAULT_PVDD_UV		(1 << 8)
#define DRV8301_FAULT_GVDD_UV		(1 << 9)
#define DRV8301_FAULT_FAULT			(1 << 10)
#define DRV8301_FAULT_GVDD_OV		(1 << 11)

#define drv8301_addr_SR1            (0x00)  //R
#define drv8301_addr_SR2            (0x01)  //R
#define drv8301_addr_CR1            (0x02)  //R/W
#define drv8301_addr_CR2            (0x03)  //R/W


/* Function prototypes -------------------------------------------------------*/
void drv8301_write_reg(uint16_t reg,uint16_t data);
uint16_t drv8301_read_reg(uint16_t reg);

void drv8301_init(void);
void drv8301_set_oc_adj(uint16_t adj);
void drv8301_set_oc_mode(uint16_t mode);
void drv8301_set_current_amp_gain(uint16_t gain);
uint16_t drv8301_read_faults(void);
void drv8301_reset_faults(void);


#ifdef __cplusplus
}
#endif

#endif /* DRV8301_H */