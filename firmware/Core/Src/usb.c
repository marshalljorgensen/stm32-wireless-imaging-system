#include "usb.h"            
#include "usbd_cdc_if.h"   
#include <string.h>        
#include <stdio.h>         
#include <stdint.h>
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "delay.h"
#include "prox.h"
#include "spi.h"
#include "cmsis_os2.h"
#include "gps.h"

uint8_t bootup = 0;
static char tx_buff[100];
extern uint32_t jpeglen;
extern osMessageQueueId_t USB_cmdHandle;
extern osMessageQueueId_t prox_cmdHandle;
extern osSemaphoreId_t CamSemHandle;
extern osMutexId_t USBMutexHandle;
extern osMutexId_t SPI1Handle;
extern osMutexId_t I2C1Handle;
extern osSemaphoreId_t GPSHandle;

uint8_t USB_Rx_main (void){
    UsbCmd_t Command;
    if (osMessageQueueGet(USB_cmdHandle, &Command, 0, osWaitForever) == osOK){
        if(strncmp(Command.text, "help", MAX_LEN) == 0) {
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > help\nCommands - help, exit, pic, gps, prox, sram\n", strlen("transmitted > help\nCommands - help, exit, pic, gps, prox, sram\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("help", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            return 0;
        }

        else if(strncmp(Command.text, "exit", MAX_LEN) == 0){
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > exit\n", strlen("transmitted > exit\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            ProxCmd_t prox_command = PROX_OFF;
            osMessageQueuePut(prox_cmdHandle, &prox_command, 0, 0);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("exit", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            return 0;
        }
    
        else if(strncmp(Command.text, "pic", MAX_LEN) == 0) {
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > pic\n", strlen("transmitted > pic\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            osSemaphoreRelease(CamSemHandle);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("pic", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            return 0;
        }
    
        else if (strncmp(Command.text, "gps", MAX_LEN) == 0) {
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > gps\n", strlen("transmitted > gps\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("gps", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            osSemaphoreRelease(GPSHandle);
            return 0;
        }
    
        else if (strncmp(Command.text, "prox", MAX_LEN) == 0) {
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > prox\n", strlen("transmitted > prox\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            ProxCmd_t prox_command = PROX_ON;
            osMessageQueuePut(prox_cmdHandle, &prox_command, 0, 0);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("prox", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            return 0;
        }
        else if(strncmp (Command.text, "sram", MAX_LEN) == 0) {
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)"transmitted > sram\n", strlen("transmitted > sram\n")) == USBD_BUSY){osDelay(1);}
            osMutexRelease(USBMutexHandle);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("sram", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            SRAM_Test();
            return 0;
        }
        else {
            snprintf(tx_buff, 100, "transmitted > %s\ninvalid command, try 'help'\n",Command.text);
            osMutexAcquire(USBMutexHandle, osWaitForever);
            while(CDC_Transmit_FS((uint8_t *)tx_buff, strlen(tx_buff)) == USBD_BUSY) {osDelay(1);}
            osMutexRelease(USBMutexHandle);
            osMutexAcquire(I2C1Handle, osWaitForever);
            WriteMenu();
            ssd1306_SetCursor(56, 12);
            ssd1306_WriteString("err", Font_7x10, White);
            ssd1306_UpdateScreen();
            osMutexRelease(I2C1Handle);
            return 0;
        }
    
    }
    else return 0;
}

void USB_Rx (uint8_t *buf, uint32_t len){
    UsbCmd_t Command;
    if (len > MAX_LEN - 1) return;
    for (uint8_t i = 0; i < len; i++){
        if (buf[i] == '\n' || buf[i] == '\r'){
            Command.text[i] = '\0';
            osMessageQueuePut(USB_cmdHandle, &Command, 0, 0);
            return;
        }
        Command.text[i] = buf[i];
    }
    return;
}

void WriteMenu(void) {
    char boot[] = "ECEN435 - Marshall Jorgensen\n";
    if (bootup == 0){
    CDC_Transmit_FS((uint8_t *)boot, strlen(boot));
    bootup = 1;
    ssd1306_WriteCommand(0xC0);
    ssd1306_WriteCommand(0xA0);
    }
    ssd1306_Fill(Black);
    ssd1306_SetCursor(0,0);
    ssd1306_WriteString("Marshall J.", Font_7x10, White);
    ssd1306_SetCursor(0,12);
    ssd1306_WriteString("Command:", Font_7x10, White);
    if (sensor == 1){
        ssd1306_SetCursor(0,24);
        ssd1306_WriteString("prox:", Font_7x10, White);
    }
    ssd1306_UpdateScreen();
}

void SRAM_Test(void){
    uint8_t SRAM_write[4] = {0x02, 0x3F, 0xFF, 0xF8};
    uint8_t SRAM_read[5] = {0x03, 0x3F, 0xFF, 0xF8, 0xFF};
    uint8_t pattern[8]   = {0xAA, 0x55, 0x00, 0xFF, 0x12, 0x34, 0x56, 0x78};
    uint8_t readback[8]  = {0};

    // Write the pattern
    osMutexAcquire(SPI1Handle, osWaitForever);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET); //Toggle SRAM CS LOW
    HAL_SPI_Transmit(&hspi1, (uint8_t *)SRAM_write, 4, 100);
    HAL_SPI_Transmit(&hspi1, pattern, 8, 100);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);

    // Read it back
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t *)SRAM_read, 5, 100);
    HAL_SPI_Receive(&hspi1, readback, 8, 100);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
    osMutexRelease(SPI1Handle);

    uint8_t result = memcmp(pattern, readback, 8);

    if (result == 0){
        osMutexAcquire(USBMutexHandle, osWaitForever);
        while(CDC_Transmit_FS((uint8_t *)"sram passed!\n", strlen("sram passed!\n")) == USBD_BUSY){osDelay(1);}
        osMutexRelease(USBMutexHandle);
        osMutexAcquire(I2C1Handle, osWaitForever);
        if (sensor == 1){ssd1306_SetCursor(0, 36);}
        else {ssd1306_SetCursor(0, 24);}
        ssd1306_WriteString("sram passed!", Font_7x10, White);
        ssd1306_UpdateScreen();
        osMutexRelease(I2C1Handle);
    }
    else{
        osMutexAcquire(USBMutexHandle, osWaitForever);
        while(CDC_Transmit_FS((uint8_t *)"sram failed :(\n", strlen("sram failed :(\n")) == USBD_BUSY){osDelay(1);}
        osMutexRelease(USBMutexHandle);
        osMutexAcquire(I2C1Handle, osWaitForever);
        if (sensor == 1){ssd1306_SetCursor(0, 36);}
        else {ssd1306_SetCursor(0, 24);}
        ssd1306_WriteString("sram failed :(", Font_7x10, White);
        ssd1306_UpdateScreen();
        osMutexRelease(I2C1Handle);
    }
    
    return;
}
