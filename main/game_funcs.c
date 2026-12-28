#include "game.h"
#include "esp_random.h"

/////////////////////////
//// INITIALIZATION ////
///////////////////////

// name: game_init
// @param game: game struct to initialize
// @function: 
// ** initialize board to empty
// ** default position to (0, 0)
// ** default difficulty to MEDIUM
// ** X always starts the game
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

// name: make_move
// @param game: game struct to update based on current position & current player
// @function
// ** validates the player's selected position, returns an error code if invalid
// ** updates the board with the specified player's token on the specified position
// ** updates the current player to be the other player
// @return: status code for whether the player's move was successful or not
// ** INVALID_POS: the player picked a spot which was either out-of-bounds or already selected
// ** VALID_POS: position was valid and move was made
uint8_t make_move(game_t *game)
{
    // error handling
    position_t pos = game->curr_player == 'X' ? game->position : get_best_move(game);
    uint8_t hpos = pos.hpos;
    uint8_t vpos = pos.vpos;
    if(game->board[hpos][vpos] != ' ')
    {
        return INVALID_POS;   // error code
    }
    // update
    game->board[hpos][vpos] = game->curr_player;
    game->curr_player = game->curr_player == 'X' ? 'O' : 'X';
    return VALID_POS;
}

/////////////////////////
////     WINNER     ////
///////////////////////

// name: calc_winning_rows
// @param board: the board to check
// @param player: the current player 
// @param count_empty: indicates if empty spots should be allowed
// @function
// ** determines how many rows allow for a win for the given player
// ** if count_empty = false we only look for actual wins
// ** if count_empty = true we look at rows where the player could win in the future 
// @return: the # of winning rows
uint8_t calc_winning_rows(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t num_winning = 0;
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        bool is_winning_row = true;
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(board[row][col] != player && (!count_empty || board[row][col != ' ']))
            {
                is_winning_row = false;
            }
        }
        if(is_winning_row)
        {
            num_winning++;
        }
    }
    return num_winning;
}

// name: calc_winning_cols
// @param board: the board to check
// @param player: the current player 
// @param count_empty: indicates if empty spots should be allowed
// @function
// ** determines how many columns allow for a win for the given player
// ** if count_empty = false we only look for actual wins
// ** if count_empty = true we look at columns where the player could win in the future 
// @return: the # of winning columns
uint8_t calc_winning_cols(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t num_winning = 0;
    for(uint8_t col = 0; col < BOARD_SIZE; col++)
    {
        bool is_winning = true;
        for(uint8_t row = 0; row < BOARD_SIZE; row++)
        {
            if(board[row][col] != player && (!count_empty || board[row][col != ' ']))
            {
                is_winning = false;
            }
        }
        if(is_winning)
        {
            num_winning++;
        }
    }
    return num_winning;
}

// name: calc_winning_diag
// @param board: the board to check
// @param player: the current player 
// @param count_empty: indicates if empty spots should be allowed
// @function
// ** determines how many diagonals allow for a win for the given player
// ** if count_empty = false we only look for actual wins
// ** if count_empty = true we look at diagonals where the player could win in the future 
// @return: the # of winning diagonals (note max here is 2)
// @note: only two possible diagonal win no matter the board size
uint8_t calc_winning_diag(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player, bool count_empty)
{
    uint8_t left_diag_wins = 1;
    uint8_t right_diag_wins = 1;
    for(uint8_t index = 0; index < BOARD_SIZE; index++)
    {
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
    return left_diag_wins + right_diag_wins;
}

// name: determine_winner
// @param game: struct whose game board will be checked for winning status
// @function: checks that the current player has won (either via row, col, or diagonal)
// ** if not a winner, return NULL
winner_t determine_winner(game_t *game)
{
    // if neither player can win with remaining moves end the game
    int num_player_wins = 
        calc_winning_rows(game->board, 'X', true) + 
        calc_winning_cols(game->board, 'X', true) + 
        calc_winning_diag(game->board, 'X', true);
    int num_computer_wins =
        calc_winning_rows(game->board, 'O', true) + 
        calc_winning_cols(game->board, 'O', true) + 
        calc_winning_diag(game->board, 'O', true);
    if(num_player_wins == 0 && num_computer_wins == 0)
    {
        return DRAW;
    }
    // if no win for current player there is no winner
    if(calc_winning_rows(game->board, game->curr_player, true) + 
    calc_winning_cols(game->board, game->curr_player, true) + 
    calc_winning_diag(game->board, game->curr_player, true) == 0)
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

// name: calc_winning_moves
// @param board: board used to determine winning moves
// @param player: player whose winning status is being determined
// @function: determines if the specified player can win in any row / col / diagonal
// @return: the # of winning moves
uint8_t calc_winning_moves(uint8_t board[BOARD_SIZE][BOARD_SIZE], uint8_t player)
{
    return calc_winning_rows(board, player, true) + 
    calc_winning_cols(board, player, true) + 
    calc_winning_diag(board, player, true);
}

// name: calc_heuristic
// @param num_wins x: the number of possible wins x has
// @param num_wins_o: the number of possible wins o has
// @param difficulty: the difficulty set by the user
// @function: determines a heuristic value which changes on difficulty
// ** EASY: f(x, o) = o - x => Favors Player
// ** MEDIUM: f(x, o) = 0   => Random
// ** HARD: f(x, o) = x - o => Favors Computer
int8_t calc_heuristic(uint8_t num_wins_x, uint8_t num_wins_o, difficulty_t difficulty)
{
    switch(difficulty)
    {
        case EASY: return num_wins_o - num_wins_x;
        case MEDIUM: return 0;
        case HARD: return num_wins_x - num_wins_o;
    }
    return 0;
}

// name: get_best_move
// @param game: struct for the game whose board will be used to determine the best move for computer
// @function: determines the best position to place for computer 
// ** uses Minimax Algorithm
// ** place O at any empty spot, then place an X in any subsequent empty spot
// ** Determine the Heuristic for all choices, determine the max of all choices
// ** Then determine the max of all choices 
// ** Hold an array for the heuristic of all choices
// ** Form a new array with only the heuristics which correspond with the maximum
// ** Randomly select any position which maximizes the result
// note: if a position is filled, its heuristic is -INF (so it won't get picked)
position_t get_best_move(game_t *game)
{
    // array for heuristics
    int8_t heuristics[BOARD_SIZE][BOARD_SIZE];
    int8_t global_max_heuristic = MIN_HEURISTIC;
    // do a 2-level dive into the game to determine the best possible move for the computer
    // this is of course dependent on the difficulty (so if EASY computer tries to make user win)
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(game->board[row][col] != ' ')
            {
                heuristics[row][col] = MIN_HEURISTIC;
            }
            else
            {
                game->board[row][col] = 'O';
                int8_t max_heuristic = 0;
                for(uint8_t row2 = 0; row2 < BOARD_SIZE; row2++)
                {
                    for(uint8_t col2 = 0; col2 < BOARD_SIZE; col2++)
                    {
                        if(game->board[row][col] == ' ')
                        {
                            game->board[row][col] = 'X';
                            uint8_t num_winning_x = calc_winning_moves(game->board, 'X');
                            uint8_t num_winning_o = calc_winning_moves(game->board, 'O');
                            int8_t next_heuristic = calc_heuristic(num_winning_x, num_winning_o, game->difficulty);
                            max_heuristic = next_heuristic > max_heuristic ? next_heuristic : max_heuristic;
                            game->board[row][col] = ' ';
                        }
                    }
                }
                heuristics[row][col] = max_heuristic;
                global_max_heuristic = max_heuristic > global_max_heuristic ? max_heuristic : global_max_heuristic;
                game->board[row][col] = ' ';
            }
        }
    }
    // determine how many row-col elements have maximum heuristic
    int num_max = 0;
    for(uint8_t row = 0; row < BOARD_SIZE; row++)
    {
        for(uint8_t col = 0; col < BOARD_SIZE; col++)
        {
            if(heuristics[row][col] == global_max_heuristic)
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
            if(heuristics[row][col] == global_max_heuristic)
            {
                max_selections[pos].hpos = row;
                max_selections[pos].vpos = col;
                pos++;
            }
        }
    }
    // obtain a random position
    return max_selections[(uint8_t) (esp_random() % num_max)];
}
