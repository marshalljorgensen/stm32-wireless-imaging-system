#include <stdio.h>         
#include <stdint.h>
#include "prox.h"
#include "usbd_cdc_if.h"
#include <string.h>
#include "ssd1306_fonts.h"
#include "ssd1306.h"
#include "cmsis_os2.h"
#include "usb.h"


#define PROX_ADDR (0x60 << 1)
uint8_t config_data_on[2] = {0x4E, 0x08};
uint8_t config_data_off[2] = {0x4F, 0x08};
uint8_t sensor = 0;
uint8_t prox_data[2] = {0};
uint16_t prox_val = 0;
char prox_buff[100] = {0};
extern osMessageQueueId_t prox_cmdHandle;
extern osMutexId_t I2C1Handle;
extern osMutexId_t USBMutexHandle;


void prox(void)
{
    ProxCmd_t prox_cmd;

    while (1)
    {
        if (sensor == 0)
        {
            osMessageQueueGet(prox_cmdHandle, &prox_cmd, 0, osWaitForever);
            if (prox_cmd == PROX_ON)
            {
                osMutexAcquire(I2C1Handle, osWaitForever);
                HAL_I2C_Mem_Write(&hi2c1, PROX_ADDR, 0x03, I2C_MEMADD_SIZE_8BIT, config_data_on, 2, HAL_MAX_DELAY);
                osMutexRelease(I2C1Handle);
                sensor = 1;
            }
        }
        else
        {
            if (osMessageQueueGet(prox_cmdHandle, &prox_cmd, 0, 500) == osOK)
            {
                if (prox_cmd == PROX_OFF)
                {
                    osMutexAcquire(I2C1Handle, osWaitForever);
                    HAL_I2C_Mem_Write(&hi2c1, PROX_ADDR, 0x03, I2C_MEMADD_SIZE_8BIT, config_data_off, 2, HAL_MAX_DELAY);
                    osMutexRelease(I2C1Handle);
                    sensor = 0;
                    WriteMenu();
                    continue;
                }
            }
            osMutexAcquire(I2C1Handle, osWaitForever);
            HAL_I2C_Mem_Read(&hi2c1, PROX_ADDR, 0x08, I2C_MEMADD_SIZE_8BIT, prox_data, 2, HAL_MAX_DELAY);
            prox_val = (prox_data[1] << 8) | prox_data[0];
            WriteMenu();
            ssd1306_SetCursor(56, 10);
            ssd1306_WriteString("prox", Font_7x10, White);
            ssd1306_SetCursor(40, 24);
            snprintf(prox_buff, 100, "0x%04X", prox_val);
            ssd1306_WriteString((uint8_t *)prox_buff, Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            snprintf(prox_buff, 100, "Proximity: 0x%04X\n", prox_val);
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)prox_buff, strlen(prox_buff)) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
        }
    }
}