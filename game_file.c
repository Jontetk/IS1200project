//#include <pic32mx.h>
#include "snake_2d.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>


 
char snakepos[2][2];
char game_array[32][8];
int game_over;
void clear_board (void) {
    for (int i = 0; i < 32; i++){
        for (int j = 0; i < 8; i++)
            game_array[i][j] = 0;
    }


}
void generate_food(void) {
    srand(time(NULL));
    int randx = rand() % 31;
    int randy = rand() % 7;
    while(game_array[randx][randy] != 0){
        int randx = rand() % 31;
        int randy = rand() % 7;
    }
    game_array[randx][randy] = -1;


}

void initsnake (void){
    game_over = 0;

    for (int i = 14; i <= 17; i++)
        game_array[i][4] = 2;
    snakepos[0][0] = 17;
    snakepos[0][1] = 4;
    snakepos[1][0] = 14;
    snakepos[1][1] = 4;
    generate_food();


}
void movetail (void) {       
        
        if (game_array[snakepos[1][0]][snakepos[1][1]] == 1) {
            if (snakepos[1][1] == 7) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][1] = 0;                
            }
            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][1] = snakepos[1][1]+1;
            }
        }
        else if (game_array[snakepos[1][0]][snakepos[1][1]] == 2) {
            if (snakepos[1][0] == 31) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][0] = 0;                
            }


            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][0] = snakepos[1][0] +1;
            }
        }
        else if (game_array[snakepos[1][0]][snakepos[1][1]] == 3) {
            if (snakepos[1][1] == 0) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][1] = 7;                
            }
            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][1] = snakepos[1][1]-1;
            }
        }
        else if (game_array[snakepos[1][0]][snakepos[1][1]] == 4) {
            if (snakepos[1][0] == 0) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][0] = 31;                
            }
            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][0] = snakepos[1][0]-1;
            }
        }



}
void checkobstacles (char obstloc[]){
    if (game_array[obstloc[0]][obstloc[1]] != -1)
        movetail();
    else {
        generate_food();
    }

    if (game_array[obstloc[0]][obstloc[1]] > 0)
            game_over = 1;

   
        
   


}


void movesnake (int direction){
    char obstlocation[2];
    if (direction == 1) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 3)
            movesnake(3);
        else if (snakepos[0][1] == 7) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 1;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = 0;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][0] = 1;
                snakepos[0][1] = 0;

            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 1;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]+1;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][snakepos[0][1]+1] = 1;
                snakepos[0][1] = snakepos[0][1]+1;
            }
        }        

    }

    else if (direction == 2) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 4)
            movesnake(4);
        else if (snakepos[0][0] == 31) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 2;
            obstlocation[0] = 0;
            obstlocation[1] = snakepos[0][1];
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[0][snakepos[0][1]] = 2;
                snakepos[0][0] = 0;
            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 2;
            obstlocation[0] = snakepos[0][0]+1;
            obstlocation[1] = snakepos[0][1];
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]+1][snakepos[0][1]] = 2;
                snakepos[0][0] = snakepos[0][0]+1;
            }
        }
        

    }

    else if (direction == 3) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 1)
            movesnake(1);
        else if (snakepos[0][1] == 0) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = 7;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][7] = 3;
                snakepos[0][1] = 7;
            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]-1;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][snakepos[0][1]-1] = 3;
                snakepos[0][1] = snakepos[0][1]-1;
            }

        }
        

    }

    else if (direction == 4) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 2)
            movesnake(2);
        else if (snakepos[0][0] == 0) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 4;
            obstlocation[0] = 31;
            obstlocation[1] = snakepos[0][1];
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[31][snakepos[0][1]] = 4;
                snakepos[0][0] = 31;
            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 4;
            obstlocation[0] = snakepos[0][0]-1;
            obstlocation[1] = snakepos[0][1];
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]-1][snakepos[0][1]] = 4;
                snakepos[0][0] = snakepos[0][0]-1;
            }
        }
        

    }




}




