#include <stdio.h>
#include "display.h"
#include "game.h"

char vertical_wall(const GameState *game,const wall *preview, int i , int j){
    if(j==0) return '|';
    if(preview!= NULL && preview->orientation == VERTICAL_WALL && j-1 == preview->wall_position.col && (i == preview->wall_position.row || i == preview->wall_position.row+1)) {
        return '&';
    }
    if((i<BOARD_SIZE-1 && game->wallrowcol[i][j-1] == VERTICAL_WALL)||(i>0 && game->wallrowcol[i-1][j-1] == VERTICAL_WALL)){
        return '#';
    }
    return '|';
}
void printboard(const GameState *game, const wall *preview){

    for(int i=0 ; i<BOARD_SIZE ; i++){
        //Top dashed
        for( int j=0 ; j<BOARD_SIZE ; j++){
            if( preview!=NULL && preview->orientation == HORIZONTAL_WALL && i == preview->wall_position.row+1 && (j==preview->wall_position.col||j==preview->wall_position.col+1)){
                
                printf("+&&&&&&&");
            }    
            else if( i>0 &&((j < BOARD_SIZE - 1 && game->wallrowcol[i-1][j] == HORIZONTAL_WALL) || (j > 0 && game->wallrowcol[i-1][j - 1] == HORIZONTAL_WALL))){
                
                printf("+#######");
            }
            else printf("+-------");
            

        }
        printf("+\n");

        //Top of Box
        for( int j=0 ; j<BOARD_SIZE ; j++){
            printf("%c ┌───┐ ", vertical_wall(game, preview, i, j));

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
            printf("%c │ %c │ ",vertical_wall(game, preview, i, j), pawn);
        }
        printf("|\n");

        //Bottom of Box
        for( int j=0 ; j<BOARD_SIZE ; j++){
            printf("%c └───┘ ",vertical_wall(game, preview, i, j));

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