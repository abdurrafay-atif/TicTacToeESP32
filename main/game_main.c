#include <stdio.h>
#include "joystick.h"
#include "max7219.h"

#define START_BUTTON    33
#define DIFFI_BUTTON    25

// function used when waiting for the player
// function exits when the player selects their move
void wait_for_player(game_t *game, adc_oneshot_unit_handle_t adc_handle)
{
    while(1)
    {
        position_t pos;
        get_joystick_reading(adc_handle, &pos);
        if(!gpio_get_level(SW_PIN))
        {
            game->position = pos;
            break;
        }
    }
}

// simulates back-and-forth between player & computer
// the player goes first, then the computer
// the grid gets updated with every turn
// winner is determined with every turn (if a winner found function exit)
winner_t play_game(game_t *game, adc_oneshot_unit_handle_t adc_handle)
{
    winner_t winner;
    while(1)
    {
        // player move
        wait_for_player(game, adc_handle);
        make_move(game);
        update_grid(game);
        display_grid();
        winner = determine_winner(game);
        if(winner != NO_WINNER)
        {
            return winner;
        }
        // computer move
        make_move(game);
        vTaskDelay(3000 / portTICK_PERIOD_MS);    // forced delay
        update_grid(game);
        display_grid();
        winner = determine_winner(game);
        if(winner != NO_WINNER)
        {
            return winner;
        }
        vTaskDelay(3000 / portTICK_PERIOD_MS);
    }
}

// initializes hardware
// when the start button is clicked the game starts (enters another function)
// if still on this function can select difficulty mode (printed on screen)
// when game ends the winner is announced
void app_main(void)
{
    game_t game;
    adc_oneshot_unit_handle_t adc_handle;
    game_init(&game);
    gpio_reset_pin(START_BUTTON);
    gpio_reset_pin(DIFFI_BUTTON);
    gpio_set_direction(START_BUTTON, GPIO_MODE_INPUT);
    gpio_set_direction(DIFFI_BUTTON, GPIO_MODE_INPUT);
    joystick_setup(&adc_handle);
    init_spi();
    init_max7219();
    while(1)
    {
        if(gpio_get_level(START_BUTTON))
        {
            game_init(&game);
            clear_grid();
            display_grid();
            vTaskDelay(1000 / portTICK_PERIOD_MS);
            winner_t winner = X_WINS; // play_game(&game, adc_handle);
            switch(winner)
            {
                case X_WINS: 
                    ESP_LOGI("ROUND OVER", "THE PLAYER WINS THIS ROUND!");
                    break;
                case O_WINS:
                    ESP_LOGI("ROUND OVER", "THE COMPUTER WINS THIS ROUND!");
                    break;
                case DRAW:
                    ESP_LOGI("ROUND OVER", "THE GAME HAS ENDED IN A DRAW!");
                    break;
                default:
                    ESP_LOGE("ERROR", "THE GAME ENDED IN AN INVALID STATE");
                    break;
            }
        }
        if(gpio_get_level(DIFFI_BUTTON))
        {
            game.difficulty = (game.difficulty + 1) % 3;
            switch(game.difficulty)
            {
                case EASY:
                    ESP_LOGI("DIFFICULTY", "EASY");
                    break;
                case MEDIUM:
                    ESP_LOGI("DIFFICULTY", "MEDIUM");
                    break;
                case HARD:
                    ESP_LOGI("DIFFICULTY", "HARD");
                    break;
                default:
                    ESP_LOGE("ERROR", "INVALID DIFFICULTY");
            }
            vTaskDelay(1000 / portTICK_PERIOD_MS);
        }
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}   
