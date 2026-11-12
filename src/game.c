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

    // game->wallrowcol[0][1] = HORIZONTAL_WALL;
}

int wall_blocks_step(const GameState *game, Position from, Position to){
    int row;
    int col;
    if(from.row < to.row){
        row = from.row;
    }
    else row = to.row;

    if(from.col < to.col){
        col = from.col;
    }
    else col = to.col;

    if(from.row == to.row){
        return (game->wallrowcol[row][col] == VERTICAL_WALL || game->wallrowcol[row-1][col] == VERTICAL_WALL);
    }
    else{
        return (game->wallrowcol[row][col] == HORIZONTAL_WALL || game->wallrowcol[row][col-1] == HORIZONTAL_WALL);
    }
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

    if(wall_blocks_step(game, game->players[current].position, next_position)) return 0;

    game->players[current].position = next_position;
    game->currentPlayer = other;

    return 1;
}

int place_wall(GameState *game, const wall *preview){

    int row = preview->wall_position.row;
    int col = preview->wall_position.col;
    int current = game->currentPlayer;
    wall_orientation orientation = preview->orientation;

    if( game->wallrowcol[row][col] != NO_WALL || game->players[current].wallsremaining <= 0){
        return 0;
    }

    if( orientation == HORIZONTAL_WALL && (game->wallrowcol[row][col] == HORIZONTAL_WALL || game->wallrowcol[row][col+1] == HORIZONTAL_WALL || game->wallrowcol[row][col-1] == HORIZONTAL_WALL)){
        return 0;
    }

    if( orientation == VERTICAL_WALL && (game->wallrowcol[row][col] == VERTICAL_WALL || game->wallrowcol[row+1][col] == VERTICAL_WALL || game->wallrowcol[row-1][col] == VERTICAL_WALL)){
        return 0;
    }

    game->players[current].wallsremaining--;
    game->wallrowcol[row][col]= preview->orientation;
    game->currentPlayer = 1-game->currentPlayer;
    return 1;

}