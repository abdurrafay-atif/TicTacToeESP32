#pragma once
#include <stdlib.h>

#include "sdkconfig.h"
#include "game.h"

// these are the pins interfacing with the LED Dot Matrix
#define CLK         14
#define DIN         13
#define CS          15
#define HOST        SPI2_HOST

#define DECODE_MODE     0x09
#define INTENSITY       0x5
#define SCAN_LIMIT      0x0B
#define SHUTDOWN        0x0C
#define DISPLAY_TEST    0x0F

#define NUM_LEDS        8

extern uint8_t grid[NUM_LEDS + 1];

// interfacing hardware
void init_spi();
void init_max7219();
void send_data(uint8_t addr, uint8_t data);
void display_grid();
void clear_grid();
void update_grid(game_t *game);  // runs after a move is made
