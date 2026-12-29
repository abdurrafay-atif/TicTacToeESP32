#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_adc/adc_oneshot.h>
#include <esp_log.h> 
#include <driver/gpio.h>
#include "sdkconfig.h" 
#include "esp_log.h"
#include "game.h"

#define VRX_PIN       ADC_CHANNEL_6
#define VRY_PIN       ADC_CHANNEL_7
#define SW_PIN        18
#define ADC_UNIT      ADC_UNIT_1        
#define ADC_BITWIDTH  ADC_BITWIDTH_12   
#define ADC_ATTEN     ADC_ATTEN_DB_12  

#define COORD_2_THRESHOLD   3000
#define COORD_1_THRESHOLD   1000

void joystick_setup(adc_oneshot_unit_handle_t *adc_handle);
uint8_t determine_coordinate(uint16_t reading);
void get_joystick_reading(adc_oneshot_unit_handle_t adc_handle, position_t *pos);


#endif