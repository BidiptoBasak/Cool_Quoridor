#include <stdio.h>
#include "game.h"
#include "display.h"
#include "input.h"

enum Mode{
    MOVE_MODE,
    WALL_MODE
};

int main(){
    #ifdef _WIN32
        #include<windows.h>
        SetConsoleOutputCP(CP_UTF8);
    #endif
    GameState game;

    initialize_game(&game);
    // readkey();

    enum Mode mode = MOVE_MODE;
    wall preview ={
        .wall_position = {3,3},
        .orientation = HORIZONTAL_WALL
    };
    int invalid_move = 0;
    

    while (1){

        printf("\033[2J\033[H");
        if(mode == WALL_MODE) printboard(&game, &preview);
        else printboard(&game,NULL);
        int result = winner(&game);
        printf("\nWalls remaining — Player 1: %d | Player 2: %d\n", game.players[0].wallsremaining, game.players[1].wallsremaining);
        if(result == 0){
            printf("\nPlayer 1 WINS, Player 2 Skill Issue\n");
            break;
        }
        if(result == 1){
            printf("\nPlayer 2 WINS, Player 1 Skill Issue\n");
            break;
        }

        printf("\nPress M to switch mode, Q to quit\n");

        if( mode == MOVE_MODE ){
            printf("Mode: Move\n");
            printf("Press W/A/S/D to move\n");
        }
        else if (mode == WALL_MODE){
            printf("Mode: Wall\n");
            printf("Press R to Rotate Wall\n");
            printf("Use W/A/S/D to navigate preview, Press Enter to place wall\n");
        }

        if(invalid_move == 1){
            printf("Invalid Move\n");
            invalid_move = 0;
        }

        fflush(stdout);

        int key = readkey();

        if(key == EOF || key == 'q'|| key == 'Q'){
            break;
        }

        if(key == 'm'|| key == 'M'){
            if( mode == MOVE_MODE){
                mode = WALL_MODE;
            }
            else{
                mode = MOVE_MODE;
            }
            continue;
        }

        if(mode == WALL_MODE){
            
            Position next = preview.wall_position;

            switch (key){
            case 'W': case 'w': next.row--; break;
            case 'S': case 's': next.row++; break;
            case 'A': case 'a': next.col--; break;
            case 'D': case 'd': next.col++; break;
            case 'R': case 'r': if(preview.orientation == HORIZONTAL_WALL){
                                   preview.orientation = VERTICAL_WALL;}
                                else{preview.orientation = HORIZONTAL_WALL;}
                                continue;
            case '\n':  if(place_wall(&game, &preview)==1){
                            mode=MOVE_MODE;
                        }
                        else{
                            invalid_move = 1;
                        }
                        continue;  
            }
            
            if (next.row >= 0 && next.row < BOARD_SIZE - 1 && next.col >= 0 && next.col < BOARD_SIZE - 1) {
                preview.wall_position = next;
            }

            continue;
        }

        int rowchange = 0;
        int colchange = 0;
        int forward = (game.currentPlayer == 0) ? 1 : -1;

        switch (key){
            case 'W': case 'w': rowchange = forward; break;
            case 'S': case 's': rowchange = -forward; break;
            case 'A': case 'a': colchange = -1; break;
            case 'D': case 'd': colchange = 1; break;
            default: continue;
        }

        if(move_pawn(&game, rowchange, colchange)!=1){
            invalid_move = 1;
        }
        
    
    }
    
    return 0;
}

