#include "drv8301.h"

sw_spi_pin drv8301_spi = {
    GPIOC,
    GPIO_PIN_9,    // CS
    GPIO_PIN_10,   // SCK
    GPIO_PIN_11,   // MISO
    GPIO_PIN_12,   // MOSI
};

/**
 * @brief Initializes the DRV8301 by setting up the SPI pins and configuring the registers.
 */
void drv8301_init(void) {
    GPIOB->BSRR = 1 << 5;  //Enable DRV8301 gate driver
    HAL_Delay(200);
    sw_spi_init(&drv8301_spi);
    
    //communication test
    drv8301_write_reg(drv8301_addr_CR1, 0x0430);
    uint16_t temp = drv8301_read_reg(drv8301_addr_CR1);
    if((temp & 0x7FF) != 0x0430){  //only compare low 11 bits
        for(int i = 0; i<5; i++)
        {
            //when error occurs, 
            GPIOB->BSRR = 0x00000002;  //pb1 high
            HAL_Delay(100);
            GPIOB->BSRR = 0x00020000;  //pb1 low
            HAL_Delay(100);
        }
    }
		GPIOB->BSRR = 0x00000001;  //pb1 high
    // Disable OC
    drv8301_write_reg(drv8301_addr_CR1, 0x0430);
    drv8301_write_reg(drv8301_addr_CR1, 0x0430);
    // Set current amplifier gain
    drv8301_set_current_amp_gain(CURRENT_AMP_GAIN);
    
}

/**
 * @brief Writes a value to a DRV8301 register.
 * @param reg The register address.
 * @param data The value to write.
 * @note D15 R/W, D14-D11 Address, D10-D0 Data
 */
void drv8301_write_reg(uint16_t reg,uint16_t data){
		uint16_t writeword = (reg << 11) | (data & 0x07FF);
    spi_pin_reset(drv8301_spi.port, drv8301_spi.cs_pin);  // CS low
    sw_spi_exchange_16bit(&drv8301_spi, writeword);
    spi_pin_set(drv8301_spi.port, drv8301_spi.cs_pin);  // CS high
}

/**
 * @brief Reads a value from a DRV8301 register.
 * @param reg The register address.
 * @return The value read from the register.
 * @note D15 R/W, D14-D11 Address, D10-D0 Data
 */
uint16_t drv8301_read_reg(uint16_t reg){
    uint16_t readword = ((reg & 0x000F) << 11) | (1 << 15);
    
    //pop the first read
    spi_pin_reset(drv8301_spi.port, drv8301_spi.cs_pin);  // CS low
    sw_spi_exchange_16bit(&drv8301_spi, readword);
    spi_pin_set(drv8301_spi.port, drv8301_spi.cs_pin);  // CS high

    //read the actual value
    spi_pin_reset(drv8301_spi.port, drv8301_spi.cs_pin);
    uint16_t result = sw_spi_exchange_16bit(&drv8301_spi, readword);
    spi_pin_set(drv8301_spi.port, drv8301_spi.cs_pin);

    return (result & 0x07FF);
}

/**
 * @brief Initializes the DRV8301 by setting up the SPI pins and configuring the registers.
 * @param adj The over current adjustment value to set during initialization.Range [0 31]. A lower value corresponds to
 * a lower current limit. See the drv8301 datasheet for how to convert these values to currents.
 * @note It works by measuring the voltage drop across drain-source of the MOSFETs and activates when it is higher than
 * a set value. Notice that this current limit is not very accurate.
 */
void drv8301_set_oc_adj(uint16_t adj){
    uint16_t temp = drv8301_read_reg(drv8301_addr_CR1);
    temp &= 0x003F;  // Clear the OC ADJ bits
    temp |= (adj & 0x1F) << 6;  // Set the new OC ADJ value
    drv8301_write_reg(drv8301_addr_CR1, temp);
}

/**
 * @brief Sets the over current protection mode of the DRV8301.
 * @param mode The over current protection mode to set.
 * @note 00£ºCurrent Limit, 01:Shutdown, 10:Report Only, 11: Disable
 */
void drv8301_set_oc_mode(uint16_t mode) {
	uint16_t temp = drv8301_read_reg(drv8301_addr_CR1);
	temp &= 0xFFCF;
	temp |= (mode & 0x03) << 4;
	drv8301_write_reg(drv8301_addr_CR1, temp);
}

/**
 * @brief Initializes the DRV8301 by setting up the SPI pins and configuring the registers.
 * @param gain The current amplifier gain to set. Supported values are 10, 20, 40 and 80.
 */
void drv8301_set_current_amp_gain(uint16_t gain) {
    uint16_t temp = drv8301_read_reg(drv8301_addr_CR2);
    temp &= ~(0x03 << 4);
    switch(gain) {
    case 10:
        temp |= (0 & 0x03) << 2;
        break;
    case 20:
        temp |= (1 & 0x03) << 2;
        break;
    case 40:
        temp |= (2 & 0x03) << 2;
        break;
    case 80:
        temp |= (3 & 0x03) << 2;
        break;
    default:
        //gain not supported
        break;
    }
    drv8301_write_reg(drv8301_addr_CR2, temp);
}

/**
 * @brief Reads the fault codes of the DRV8301.
 * @return The fault codes, where the bits represent the following:
 * Bit 0: FETLC_OC
 * Bit 1: FETHC_OC
 * Bit 2: FETLB_OC
 * Bit 3: FETHB_OC
 * Bit 4: FETLA_OC
 * Bit 5: FETHA_OC
 * Bit 6: OTW
 * Bit 7: OTSD
 * Bit 8: PVDD_UV
 * Bit 9: GVDD_UV
 * Bit 10: FAULT
 * Bit 11: GVDD_OV
 */
uint16_t drv8301_read_faults(void){
    uint16_t r0 = drv8301_read_reg(0);
	uint16_t r1 = drv8301_read_reg(1);
	return (r0 & 0x3FF) | ((r1 & 0x80) << 4);
}

/**
 * @brief Reset all latched faults.
 */
void drv8301_reset_faults(void) {
	uint16_t reg = drv8301_read_reg(2);
	reg |= 1 << 2;
	drv8301_write_reg(2, reg);
	drv8301_set_current_amp_gain(CURRENT_AMP_GAIN);
}