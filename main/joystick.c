#include "joystick.h"

void joystick_setup(adc_oneshot_unit_handle_t *adc_handle)
{
    adc_oneshot_unit_init_cfg_t init_config =       // ADC Unit Config
    {
        .unit_id = ADC_UNIT,
        .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, adc_handle));

    adc_oneshot_chan_cfg_t config =                 // ADC Channel Config
    {
        .bitwidth = ADC_BITWIDTH,
        .atten = ADC_ATTEN,
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(*adc_handle, VRX_PIN, &config));
    ESP_ERROR_CHECK(adc_oneshot_config_channel(*adc_handle, VRY_PIN, &config));

    gpio_reset_pin(SW_PIN);                         // Push Button Config (for Joystick)
    gpio_set_direction(SW_PIN, GPIO_MODE_INPUT);
}

// converts the readings into coordinates for the TTT Board
uint8_t determine_coordinate(uint16_t reading)
{
    if(reading > COORD_2_THRESHOLD)
    {
        return 2;
    }
    else if(reading > COORD_1_THRESHOLD)
    {
        return 1;
    }
    return 0;
}

// gets the correct position_t from the reading 
// vrx corresponds to the column (inverted)
// vry corresponds to the row
void get_joystick_reading(adc_oneshot_unit_handle_t adc_handle, position_t *pos)
{
    int vrx, vry;
    ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, VRX_PIN, &vrx));
    ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, VRY_PIN, &vry));
    pos->hpos = determine_coordinate(vry);
    pos->vpos = BOARD_SIZE - determine_coordinate(vrx) - 1;
}