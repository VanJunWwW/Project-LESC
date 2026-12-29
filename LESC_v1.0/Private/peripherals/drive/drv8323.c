#include "drv8323.h"

uint16_t DRV8323_REG[7];

void Drv8323_WriteReg(SPI_HandleTypeDef *hspi, uint16_t reg,uint16_t data){
    uint16_t writeword = ((reg << 11) | (data & 0x07FF));
    GPIOB->BSRR = GPIO_PIN_4 << 16;
    HAL_SPI_Transmit(hspi, (uint8_t*)&writeword, 1, 1);
    GPIOB->BSRR = GPIO_PIN_4;
}

uint16_t Drv8323_ReadReg(SPI_HandleTypeDef *hspi, uint16_t reg){
    uint16_t readword = ((reg << 11) | 0x8000);  // Set the read bit
    GPIOB->BSRR = GPIO_PIN_4 << 16;
    HAL_SPI_TransmitReceive(hspi, (uint8_t*)&readword, (uint8_t*)&readword, 1, 1);
    GPIOB->BSRR = GPIO_PIN_4;
    return readword & 0x07FF;
}

void Drv8323_Init(SPI_HandleTypeDef *hspi){
    GPIOA->BSRR = GPIO_PIN_15;
    HAL_Delay(10);  // wait for DRV8323 to power up
    GPIOC->BSRR = GPIO_PIN_6;
    HAL_Delay(10);
    GPIOC->BSRR = GPIO_PIN_6 << 16;   
    Drv8323_WriteReg(hspi, Drv8323_Addr_DriveControl, 0x0001);  // use default settings
    Drv8323_WriteReg(hspi, Drv8323_Addr_GateDriveHS, 0x03FF);  // Isource = 1A | Isink = 2A
    Drv8323_WriteReg(hspi, Drv8323_Addr_GateDriveLS, 0x07CF);  // Isource = 570mA | Isink = 2A
    Drv8323_WriteReg(hspi, Drv8323_Addr_OCPControl, 0x0015);  // deadtime: 50ns | OCP: Vds = 0.53V(75A)
    Drv8323_WriteReg(hspi, Drv8323_Addr_CSAControl, 0x0280);  // use default settings

    DRV8323_REG[0] = Drv8323_ReadReg(hspi, Drv8323_Addr_FaultStatus);
    DRV8323_REG[1] = Drv8323_ReadReg(hspi, Drv8323_Addr_VgsStatus);
    DRV8323_REG[2] = Drv8323_ReadReg(hspi, Drv8323_Addr_DriveControl);
    DRV8323_REG[3] = Drv8323_ReadReg(hspi, Drv8323_Addr_GateDriveHS);
    DRV8323_REG[4] = Drv8323_ReadReg(hspi, Drv8323_Addr_GateDriveLS);
    DRV8323_REG[5] = Drv8323_ReadReg(hspi, Drv8323_Addr_OCPControl);
    DRV8323_REG[6] = Drv8323_ReadReg(hspi, Drv8323_Addr_CSAControl);
}