#include "gps.h"


#include "gps.h"
#include <stdio.h>
#include <string.h>



extern osMutexId_t USBMutexHandle;
extern osMutexId_t I2C1Handle;


void gps_test(void){
    CAN_TxHeaderTypeDef TestHeader = {0};
    uint8_t packet[8] = {0};


}



void gps(void)
{

    char coords[18];
    char gpsbuff[100];



    while ((HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, (uint8_t *)&coords[0])) == 0);

    while ((HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, (uint8_t *)&coords[0])) != 0){osDelay(5);}
    if (coords[1] == 'O') {
            while ((HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, (uint8_t *)&coords[0])) != 0){osDelay(5);}
    }
    coords[8] = ' ';
    while ((HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxHeader, (uint8_t *)&coords[9])) != 0){osDelay(5);}
    coords[17] = '\0';

    osMutexAcquire(I2C1Handle, osWaitForever);
    ssd1306_SetCursor(0, 36);
    ssd1306_WriteString("coords:", Font_7x10, White);
    ssd1306_SetCursor(0, 48);
    ssd1306_WriteString((uint8_t *)gpsbuff, Font_7x10, White);
    ssd1306_UpdateScreen();
    osMutexRelease(I2C1Handle);

    snprintf(gpsbuff, 100, "Coordinates: %s\n", coords);
    osMutexAcquire(USBMutexHandle, osWaitForever);
    while((CDC_Transmit_FS((uint8_t *)gpsbuff, strlen(gpsbuff))) == USBD_BUSY) {osDelay(1);}
    osMutexRelease(USBMutexHandle);
    snprintf(gpsbuff, 100, "%s", coords);

    

    return;
}

