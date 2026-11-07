#include <stdio.h>
#include "display.h"
#include "game.h"

void printboard(const GameState *game, const wall *preview){

    for(int i=0 ; i<BOARD_SIZE ; i++){
        //Top dashed
        for( int j=0 ; j<BOARD_SIZE ; j++){
            if( preview!=NULL && preview->orientation == HORIZONTAL_WALL && i == preview->wall_position.row+1 && (j==preview->wall_position.col||j==preview->wall_position.col+1)){
                
                printf("+=======");
            }    
            else if(game->wallrowcol[i][j]==HORIZONTAL_WALL){
                printf("+#######");
            }
            else printf("+-------");
            

        }
        printf("+\n");

        //Top of Box
        for( int j=0 ; j<BOARD_SIZE ; j++){
            printf("| ┌───┐ ");

        }
        printf("|\n");

        //Middle of Box
        for( int j=0 ; j<BOARD_SIZE ; j++){
            char pawn = ' ';
            for(int player = 0 ; player < PLAYER_COUNT ; player++){
                Position position = game->players[player].position;
                if(position.row == i && position.col == j){
                    pawn = '1' + player; 
                    break;
                } 
            }
            printf("| │ %c │ ", pawn);
        }
        printf("|\n");

        //Bottom of Box
        for( int j=0 ; j<BOARD_SIZE ; j++){
            printf("| └───┘ ");

        }
        printf("|\n");
    }
        //Bottom dashed
        for( int j=0 ; j<BOARD_SIZE ; j++){
            printf("+-------");

        }
        printf("+\n");

        printf("\nCurrent Player: %d", game->currentPlayer+1);   

    return;
}