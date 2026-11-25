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
#include "main.h"

void gps(void);