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

typedef struct{
    Player players[PLAYER_COUNT];
    int currentPlayer;
}GameState;

void initialize_game(GameState *game);

int move_pawn(GameState *game,  int rowchange, int colchange);

#endif

