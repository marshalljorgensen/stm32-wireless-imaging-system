#ifndef USB_H
#define USB_H

#define MAX_LEN 8

#include <stdint.h>
#include "usbd_cdc_if.h"   


void USB_Rx(uint8_t *buf, uint32_t len);  
uint8_t USB_Rx_main(void);
void usb_boot(void);
typedef struct {
    char text[MAX_LEN];
} UsbCmd_t;
void SRAM_Test(void);
void WriteMenu(void);
#endif