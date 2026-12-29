#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define BOARD_SIZE              3

#define INVALID_POS             0
#define VALID_POS               1

#define MIN_HEURISTIC_FILLED   -10
#define MIN_HEURISTIC_X_WIN    -9  // may not be min but definitely cannot attain lower than this
#define MAX_HEURISTIC           9  
#define MAX_HEURISTIC_O_WIN     10

typedef enum
{
    X_WINS,
    O_WINS,
    DRAW,
    NO_WINNER
}
winner_t;

typedef enum
{
    EASY, 
    MEDIUM,
    HARD
}
difficulty_t;

typedef struct
{
    uint8_t hpos;
    uint8_t vpos;
}
position_t;

typedef struct
{  
    uint8_t board[BOARD_SIZE][BOARD_SIZE];          // live board
    position_t position;                            // position to place next 
    difficulty_t difficulty;                        // EASY, MEDIUM, HARD
    uint8_t curr_player;                            // determines if 'X' or 'O' is placed                                  
}
game_t;

void game_init(game_t *game);        
uint8_t make_move(game_t *game);            

uint8_t calc_winning_rows(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty);
uint8_t calc_winning_cols(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty);
uint8_t calc_winning_diag(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty);
winner_t determine_winner(game_t *game);

uint8_t calc_winning_moves(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player);      
int8_t calc_heuristic(game_t *game);
position_t get_best_move(game_t *game);  
void computer_move(game_t *game);

#endif