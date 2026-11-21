#include"game.h"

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
        .currentPlayer = 0,
        .mode = MOVE_MODE,
        .invalid_move = 0
    }; 

}

int wall_blocks_step(const GameState *game, Position from, Position to){
    int row;
    int col;
    if (from.row < to.row) {
        row = from.row;
    }
    else row = to.row;

    if (from.col < to.col) {
        col = from.col;
    }
    else col = to.col;

    if (from.row == to.row) {
        return (
            (row < BOARD_SIZE-1 && game->wallrowcol[row][col] == VERTICAL_WALL) ||
            (row > 0 && game->wallrowcol[row-1][col] == VERTICAL_WALL)
        );
    }
    else {
        return (
            (col < BOARD_SIZE-1 && game->wallrowcol[row][col] == HORIZONTAL_WALL) ||
            (col > 0 && game->wallrowcol[row][col-1] == HORIZONTAL_WALL)
        );
    }
}

int move_pawn(GameState *game,  int rowchange, int colchange) {

    int current = game->currentPlayer;
    int other = 1-current;

    Position initial_position = game->players[current].position;
    Position opponent_position = game->players[other].position;
    Position next_position = initial_position;

    next_position.row += rowchange;
    next_position.col += colchange;

    if (next_position.row < 0 || next_position.row >= BOARD_SIZE ||
       next_position.col < 0 || next_position.col >= BOARD_SIZE) return 0;
    
    if (rowchange != 0 && colchange != 0){

        if (!((initial_position.row == opponent_position.row &&
              next_position.col == opponent_position.col)   ||
             (initial_position.col == opponent_position.col &&
              next_position.row == opponent_position.row)
        )) return 0;

        if (wall_blocks_step(game, initial_position, opponent_position)) return 0;
        if (wall_blocks_step(game, opponent_position, next_position)) return 0;

        Position beyond = opponent_position;
        beyond.row += (opponent_position.row - initial_position.row);
        beyond.col += (opponent_position.col - initial_position.col);

        if (!(beyond.row < 0 || beyond.row >= BOARD_SIZE || beyond.col < 0 || beyond.col >= BOARD_SIZE)&&(!wall_blocks_step(game, opponent_position, beyond))) return 0;
    }
    else{
        if (wall_blocks_step(game, game->players[current].position, next_position)) return 0;

        if (next_position.row == opponent_position.row && next_position.col == opponent_position.col){
            next_position.row += rowchange;
            next_position.col += colchange;
            if(next_position.row < 0 || next_position.row >= BOARD_SIZE ||
               next_position.col < 0 || next_position.col >= BOARD_SIZE) return 0;
            if(wall_blocks_step(game, opponent_position, next_position)) return 0;
        } 
    }

    game->players[current].position = next_position;
    game->currentPlayer = other;

    return 1;
}

int check_path(const GameState *game, Position current , int goal_row , int visited[BOARD_SIZE][BOARD_SIZE] ){
    
    if(current.row == goal_row){
        return 1;
    }
    visited[current.row][current.col] = 1;
    Position neighbour[] = {
        {current.row+1, current.col},
        {current.row-1, current.col},
        {current.row, current.col+1},
        {current.row, current.col-1},
    };

    for(int i=0 ; i<4 ; i++){

        Position next = neighbour[i];
        if(next.row>=0 && next.row<BOARD_SIZE && next.col>=0 && next.col<BOARD_SIZE){
            if(wall_blocks_step(game, current, next) || visited[next.row][next.col]){
                continue;
            }
            if(check_path(game, next, goal_row, visited)){
                return 1;
            }
        }
    }
    return 0;
}

int player_has_path(GameState *game, int player){
    int visited[BOARD_SIZE][BOARD_SIZE] = {0};
    int goal_row;
    if(player == 0){
        goal_row = BOARD_SIZE-1;
    }else goal_row = 0;

    return (check_path(game,game->players[player].position, goal_row, visited )) ;

}

int place_wall(GameState *game, const wall *preview){

    int row = preview->wall_position.row;
    int col = preview->wall_position.col;
    int current = game->currentPlayer;
    wall_orientation orientation = preview->orientation;

    if( game->wallrowcol[row][col] != NO_WALL || game->players[current].wallsremaining <= 0){
        return 0;
    }

    if( orientation == HORIZONTAL_WALL && ((col > 0 && game->wallrowcol[row][col-1] == HORIZONTAL_WALL )|| (col+1 < BOARD_SIZE-1 && game->wallrowcol[row][col+1] == HORIZONTAL_WALL ))){
        return 0;
    }

    if( orientation == VERTICAL_WALL && ((row > 0 && game->wallrowcol[row-1][col] == VERTICAL_WALL) || (row+1 < BOARD_SIZE-1 && game->wallrowcol[row+1][col] == VERTICAL_WALL))){
        return 0;
    }

    GameState trial = *game;
    trial.wallrowcol[row][col] = orientation;

    if( !player_has_path(&trial, 0) || !player_has_path(&trial, 1) ){
        return 0;
    }

    game->players[current].wallsremaining--;
    game->wallrowcol[row][col]= preview->orientation;
    game->currentPlayer = 1-game->currentPlayer;
    return 1;

}

int winner(const GameState *game){
    if(game->players[0].position.row == BOARD_SIZE-1){
        return 0;
    }
    if(game->players[1].position.row == 0){
        return 1;
    }
    return -1;
}