#include "game.h"
#include "esp_random.h"

/////////////////////////
//// INITIALIZATION ////
///////////////////////

// initializes board to empty & sets initial conditions for game_t
void game_init(game_t *game)
{
    // board init
    for(int row = 0; row < BOARD_SIZE; row++)
    {
        for(int col = 0; col < BOARD_SIZE; col++)
        {
            game->board[row][col] = ' ';
        }
    }
    // miscelleanous parameters
    game->position.hpos = 0;
    game->position.vpos = 0;
    game->difficulty = MEDIUM;
    game->curr_player = 'X';
}

/////////////////////////
////     PLAYER     ////
///////////////////////

// determines the next position
// if player it is whatever they selected
// if computer it is based on result of get_best_move()
// sets position & board (player switch occurs in callee function)
void make_move(game_t *game)
{
    position_t pos = game->curr_player == 'X' ? game->position : get_best_move(game);
    game->position = pos;
    game->board[pos.hpos][pos.vpos] = game->curr_player;
}

/////////////////////////
////     WINNER     ////
///////////////////////

// calculates the # of winning row selections for the specified player
// count_empty = true when calculating for heuristic function (to calculate OWLS)
uint8_t calc_winning_rows(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t num_winning = 0;
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        bool contains_player = false;
        bool is_winning_row = true;
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(board[row][col] == player)
            {
                contains_player = true;
            }
            if(board[row][col] != player && (!count_empty || board[row][col] != ' '))
            {
                is_winning_row = false;
            }
        }
        if(is_winning_row && contains_player)
        {
            num_winning++;
        }
    }
    return num_winning;
}

// calculates the # of winning column selections for the specified player
// count_empty = true when calculating for heuristic function (to calculate OWLS)
uint8_t calc_winning_cols(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t num_winning = 0;
    for(uint8_t col = 0; col < BOARD_SIZE; col++)
    {
        bool contains_player = false;
        bool is_winning = true;
        for(uint8_t row = 0; row < BOARD_SIZE; row++)
        {
            if(board[row][col] == player)
            {
                contains_player = true;
            }
            if(board[row][col] != player && (!count_empty || board[row][col] != ' '))
            {
                is_winning = false;
            }
        }
        if(is_winning && contains_player)
        {
            num_winning++;
        }
    }
    return num_winning;
}

// calculates the # of winning diagonal selections for the specified player
// count_empty = true when calculating for heuristic function (to calculate OWLS)
uint8_t calc_winning_diag(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t left_diag_wins = 1;
    uint8_t right_diag_wins = 1;
    bool contains_player_left = false;
    bool contains_player_right = false;
    for(uint8_t index = 0; index < BOARD_SIZE; index++)
    {
        if(board[index][index] == player)
        {
            contains_player_left = true;
        }
        if(board[index][BOARD_SIZE - index - 1] == player)
        {
            contains_player_right = true;
        }
        if(board[index][index] != player && (!count_empty || board[index][index] != ' '))
        {
            left_diag_wins = 0;
        }
        if(board[index][BOARD_SIZE - index - 1] != player && 
        (!count_empty || board[index][BOARD_SIZE - index - 1] != ' '))
        {
            right_diag_wins = 0;
        }
    }
    return (contains_player_left ? left_diag_wins : 0) + (contains_player_right ? right_diag_wins : 0);
}

// calculates the winner by checking if the current player has a winning move
// indicates draw if user nor computer can win no matter what
winner_t determine_winner(game_t *game)
{
    // if neither player can win with remaining moves end the game, declare draw
    uint8_t num_player_wins = 
        calc_winning_rows(game->board, 'X', true) + 
        calc_winning_cols(game->board, 'X', true) + 
        calc_winning_diag(game->board, 'X', true);
    uint8_t num_computer_wins =
        calc_winning_rows(game->board, 'O', true) + 
        calc_winning_cols(game->board, 'O', true) + 
        calc_winning_diag(game->board, 'O', true);
    if(num_player_wins == 0 && num_computer_wins == 0)
    {
        return DRAW;
    }
    // if no win for current player there is no winner
    if(calc_winning_rows(game->board, game->curr_player, false) + 
    calc_winning_cols(game->board, game->curr_player, false) + 
    calc_winning_diag(game->board, game->curr_player, false) == 0)
    {
        return NO_WINNER;
    }
    // otherwise a player won, which is whoever is the current player
    switch(game->curr_player)
    {
        case 'X': return X_WINS;
        case 'O': return O_WINS;
        default: return NO_WINNER;
    }
    return NO_WINNER;
}

///////////////////////////
/////        AI       /////
///////////////////////////

// calculates all OWLS (lines which contain the player's token & not the other player's token)
// does it for the specified player (by calling funcs for each type of win)
uint8_t calc_winning_moves(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player)
{
    return calc_winning_rows(board, player, true) + 
    calc_winning_cols(board, player, true) + 
    calc_winning_diag(board, player, true);
}

// calculates heuristic value based on difficulty
// first calculates OWLS for both players
// on EASY it favors the user
// on MEDIUM it is random
// on HARD it favors computer, and computer prevents moves which may allow user to win
int8_t calc_heuristic(game_t *game)
{
    uint8_t num_wins_x = calc_winning_moves(game->board, 'X');
    uint8_t num_wins_o = calc_winning_moves(game->board, 'O');
    switch(game->difficulty)
    {
        case EASY: return num_wins_x - num_wins_o;
        case MEDIUM: return 0;
        case HARD: return determine_winner(game) == X_WINS ? MIN_HEURISTIC_X_WIN : num_wins_o - num_wins_x;
    }
    return 0;
}

// uses minimax algorithm to determine best move for computer
// does a 2-level deep search
// extracts all best moves, and randomly picks from them
position_t get_best_move(game_t *game)
{
    // array for heuristics
    int8_t heuristics[BOARD_SIZE][BOARD_SIZE];
    int8_t max_heuristic = MIN_HEURISTIC_FILLED;
    // do a 2-level dive into the game to determine the best possible move for the computer
    // this is of course dependent on the difficulty (so if EASY computer tries to make user win)
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(game->board[row][col] != ' ')
            {
                heuristics[row][col] = MIN_HEURISTIC_FILLED;
            }
            else
            {
                game->board[row][col] = 'O';
                // ensure computer picks winning move if not on EASY mode
                if(determine_winner(game) == O_WINS && game->difficulty != EASY)
                {
                    heuristics[row][col] = MAX_HEURISTIC_O_WIN;
                    max_heuristic = MAX_HEURISTIC_O_WIN;
                    game->board[row][col] = ' ';
                    continue;
                }
                int8_t min_heuristic = MAX_HEURISTIC;
                game->curr_player = 'X';
                for(uint8_t row2 = 0; row2 < BOARD_SIZE; row2++)
                {
                    for(uint8_t col2 = 0; col2 < BOARD_SIZE; col2++)
                    {
                        if(game->board[row2][col2] == ' ')
                        {
                            game->board[row2][col2] = 'X';
                            int8_t next_heuristic = calc_heuristic(game);
                            min_heuristic = next_heuristic < min_heuristic ? next_heuristic : min_heuristic;
                            game->board[row2][col2] = ' ';
                        }
                    }
                }
                game->curr_player = 'O';
                heuristics[row][col] = min_heuristic;
                max_heuristic = min_heuristic > max_heuristic ? min_heuristic : max_heuristic;
                game->board[row][col] = ' ';
            }
        }
    }
    // determine how many row-col elements have maximum heuristic
    uint8_t num_max = 0;
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(heuristics[row][col] == max_heuristic)
            {
                num_max++;
            }
        }
    }
    // array for row-col elements with maximum heuristics; extract each one
    position_t max_selections[num_max];
    uint8_t pos = 0;
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(heuristics[row][col] == max_heuristic)
            {
                max_selections[pos].hpos = row;
                max_selections[pos].vpos = col;
                pos++;
            }
        }
    }
    // obtain a random position
    return max_selections[((uint8_t) esp_random()) % num_max];
}
