#include "max7219.h"

#include "driver/spi_master.h"

uint8_t grid[NUM_LEDS + 1] = {0};
static spi_device_handle_t dot_matrix = NULL;

void init_spi() 
{
    esp_err_t ret;

    spi_bus_config_t buscfg = 
    {
        .miso_io_num = -1,
        .mosi_io_num = DIN,
        .sclk_io_num = CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32,
    };

    spi_device_interface_config_t devcfg = 
    {
        .clock_speed_hz = 1000000, 
        .mode = 0,                
        .spics_io_num = CS,
        .queue_size = 1,
        .flags = SPI_DEVICE_HALFDUPLEX,
        .pre_cb = NULL,
        .post_cb = NULL,
    };

    ret = spi_bus_initialize(HOST, &buscfg, SPI_DMA_CH_AUTO); 
    ESP_ERROR_CHECK(ret);

    ret = spi_bus_add_device(HOST, &devcfg, &dot_matrix); 
    ESP_ERROR_CHECK(ret);
}

void init_max7219() 
{
    send_data(DISPLAY_TEST, 0);   
    send_data(SCAN_LIMIT, 0x07);  
    send_data(DECODE_MODE, 0x00); 
    send_data(INTENSITY, 0x07);   
    send_data(SHUTDOWN, 1);
}

void send_data(uint8_t addr, uint8_t data) 
{
    uint8_t spi_send[] = {addr, data};

    spi_transaction_t msg = 
    {
        .length = 8 * 2,
        .tx_buffer = spi_send,
    };

    ESP_ERROR_CHECK(spi_device_polling_transmit(dot_matrix, &msg));
}

void display_grid() 
{
    for(uint8_t i = 1; i < NUM_LEDS + 1; i++)
    {
        send_data(i, grid[i - 1]);
    }
}

void clear_grid()
{
    for(uint8_t i = 0; i < NUM_LEDS + 1; i++)
    {
        grid[i] = 0;
    }
}

void update_grid(game_t *game)
{
    // current position
    uint8_t hpos = game->position.hpos; 
    uint8_t vpos = BOARD_SIZE - game->position.vpos - 1; // adjustment
    // X patterns
    uint8_t top_x = 0b101 << 5;
    uint8_t mid_x = 0b010 << 5;
    uint8_t bot_x = 0b101 << 5;
    // O patterns
    uint8_t top_o = 0b111 << 5;
    uint8_t mid_o = 0b101 << 5;
    uint8_t bot_o = 0b111 << 5;
    // update grid according to current player & position specified
    switch(game->curr_player)
    {
        case 'X':
            grid[hpos * 3] |= (top_x >> (vpos * 3));
            grid[hpos * 3 + 1] |= (mid_x >> (vpos * 3));
            grid[hpos * 3 + 2] |= (bot_x >> (vpos * 3));
            break;
        case 'O':
            grid[hpos * 3] |= (top_o >> (vpos * 3));
            grid[hpos * 3 + 1] |= (mid_o >> (vpos * 3));
            grid[hpos * 3 + 2] |= (bot_o >> (vpos * 3));
            break;
        default: break;
    }
}