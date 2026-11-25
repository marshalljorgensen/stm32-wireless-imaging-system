#ifndef PROX_H
#define PROX_H

#include <stdint.h>
#include <stdio.h>


extern uint8_t prox_data[2];
extern uint16_t prox_val;
extern char prox_buff[100];
extern uint8_t sensor;
extern uint8_t config_data_on[2];// configuration 0x42 has the sensor on, 0x43 turns it off
extern uint8_t config_data_off[2]; // 0x43 turns it off
typedef enum {
    PROX_ON,   // = 0
    PROX_OFF     // = 1
} ProxCmd_t;
void prox(void);

#endif