#include"game.h"
#include <threads.h>

void initialize_game(GameState *game){

    *game = (GameState){
        .players = {
            {
                .position = { 0 , BOARD_SIZE/2 },
                .wallsremaining = INITIAL_WALLS
            },
            {
                .position = { BOARD_SIZE - 1 , BOARD_SIZE/2 },
                .wallsremaining = INITIAL_WALLS
            }
        },
        .currentPlayer = 0
    }; 
}

int move_pawn(GameState *game,  int rowchange, int colchange){

    int current = game->currentPlayer;
    int other = 1-current;

    Position next_position = game->players[current].position;

    next_position.row += rowchange;
    next_position.col += colchange;

    if(next_position.row < 0 || next_position.row >= BOARD_SIZE || next_position.col < 0 || next_position.col >= BOARD_SIZE) return 0;
    
    Position opponent_position = game->players[other].position;

    if(next_position.row == opponent_position.row && next_position.col == opponent_position.col) return 0;

    game->players[current].position = next_position;
    game->currentPlayer = other;

    return 1;
}

void place_wall(GameState *game, const wall *preview){

    int row = preview->wall_position.row;
    int col = preview->wall_position.col;

    game->wallrowcol[row][col]= preview->orientation;
    game->currentPlayer = 1-game->currentPlayer;

}