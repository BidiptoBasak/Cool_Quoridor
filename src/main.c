#include <stdio.h>
#include "game.h"
#include "display.h"
#include "input.h"


int main(){
    #ifdef _WIN32
        #include<windows.h>
        SetConsoleOutputCP(CP_UTF8);
    #endif
    GameState game;

    initialize_game(&game);

    wall preview ={
        .wall_position = {3,3},
        .orientation = HORIZONTAL_WALL
    };
    
    while (1){

        // printf("\033[2J\033[H");

        if(game.mode == WALL_MODE) printboard(&game, &preview);
        else printboard(&game,NULL);

        int result = winner(&game);
        if(result == 0){
            break;
        }
        if(result == 1){
            break;
        }

        fflush(stdout);

        if(game.invalid_move == 1){
            printf("Invalid Move\n");
            game.invalid_move = 0;
        }

        int key = readkey();

        if(key == EOF || key == 'q'|| key == 'Q'){
            break;
        }

        if(key == 'm'|| key == 'M'){
            if( game.mode == MOVE_MODE){
                game.mode = WALL_MODE;
            }
            else{
                game.mode = MOVE_MODE;
            }
            continue;
        }

        if(game.mode == WALL_MODE){
            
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
                            game.mode=MOVE_MODE;
                        }
                        else{
                            game.invalid_move = 1;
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

        switch (key){
            case 'W': case 'w': rowchange = -1; break;
            case 'S': case 's': rowchange = 1; break;
            case 'A': case 'a': colchange = -1; break;
            case 'D': case 'd': colchange = 1; break;
            case 'T': case 't': rowchange = -1 ; colchange = -1; break;
            case 'Y': case 'y': rowchange = -1 ; colchange = 1; break;
            case 'G': case 'g': rowchange = 1 ; colchange = -1; break;
            case 'H': case 'h': rowchange = 1 ; colchange = 1; break;
            default: continue;
        }

        if(move_pawn(&game, rowchange, colchange)!=1){
            game.invalid_move = 1;
        }
        
    
    }
    
    return 0;
}

