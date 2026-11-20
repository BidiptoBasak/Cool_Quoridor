#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include "input.h"

int readkey(){

    struct termios original;

    if(tcgetattr(STDIN_FILENO, &original)==-1){
        return EOF;
    }

    struct termios settings = original;
    settings.c_lflag &= ~( ICANON | ECHO | ISIG);
    settings.c_cc[VMIN] = 1;
    settings.c_cc[VTIME] = 0;

    if(tcsetattr(STDIN_FILENO, TCSANOW, &settings)==-1){        
        return EOF;
    }

    int key = getchar();

    if(tcsetattr(STDIN_FILENO, TCSANOW, &original)==-1){
        return EOF;
    }

    if(key =='\003'){
        return EOF;
    }

    return key;
}