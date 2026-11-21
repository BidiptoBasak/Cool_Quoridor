#ifndef GAME_H
#define GAME_H

#define BOARD_SIZE 9
#define PLAYER_COUNT 2
#define INITIAL_WALLS 10

typedef struct{
    int row;
    int col;
}Position;

typedef struct{
    Position position;
    int wallsremaining;
}Player;

typedef enum{
    MOVE_MODE,
    WALL_MODE
}Mode;

typedef enum{
    NO_WALL,
    HORIZONTAL_WALL,
    VERTICAL_WALL
}wall_orientation;

typedef struct{
    Position wall_position;
    wall_orientation orientation;
}wall;

typedef struct{
    Player players[PLAYER_COUNT];
    int currentPlayer;
    wall_orientation wallrowcol[BOARD_SIZE-1][BOARD_SIZE-1];
    Mode mode;
    int invalid_move;
}GameState;

void initialize_game(GameState *game);

int move_pawn(GameState *game,  int rowchange, int colchange);

int place_wall(GameState *game, const wall *preview);

int winner(const GameState *game);

#endif

