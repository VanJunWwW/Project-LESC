#ifndef DRV8323_H
#define DRV8323_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"
#include "spi.h"
#include "datatypes.h"

#define Drv8323_Addr_FaultStatus     0x00
#define Drv8323_Addr_VgsStatus       0x01
#define Drv8323_Addr_DriveControl    0x02
#define Drv8323_Addr_GateDriveHS     0x03
#define Drv8323_Addr_GateDriveLS     0x04
#define Drv8323_Addr_OCPControl      0x05
#define Drv8323_Addr_CSAControl      0x06   


void Drv8323_WriteReg(SPI_HandleTypeDef *hspi, uint16_t reg,uint16_t data);
uint16_t Drv8323_ReadReg(SPI_HandleTypeDef *hspi, uint16_t reg);
void Drv8323_Init(SPI_HandleTypeDef *hspi);

#ifdef __cplusplus
}
#endif

#endif /* DRV8323_H */