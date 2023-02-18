//#include <pic32mx.h>
#include "snake_2d.h"
#include <stdlib.h>
#include <stdio.h>
char snakepos[2][2];
char game_array[32][8];
void initsnake (void){
    for (int i = 14; i <= 17; i++)
        game_array[i][4] = 2;
    snakepos[0][0] = 17;
    snakepos[0][1] = 4;
    snakepos[1][0] = 14;
    snakepos[1][1] = 4;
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
char checkobstacles (char obstloc[]){
    if (game_array[obstloc[0]][obstloc[1]] > 0)
        printf("Replace with game over routine");
    else if (game_array[obstloc[0]][obstloc[1]] == -1)
        return -1;
    else 
        return 0;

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
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]][0] = 1;
            snakepos[0][1] = 0;
            if (obstcheck == 0)
                movetail();

        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 1;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]+1;
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]][snakepos[0][1]+1] = 1;
            snakepos[0][1] = snakepos[0][1]+1;
            if (obstcheck == 0)
                movetail();

        }        

    }

    else if (direction == 2) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 4)
            movesnake(4);
        else if (snakepos[0][0] == 31) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 2;
            obstlocation[0] = 0;
            obstlocation[1] = snakepos[0][1];
            char obstcheck = checkobstacles(obstlocation);
            game_array[0][snakepos[0][1]] = 2;
            snakepos[0][0] = 0;
            if (obstcheck == 0)
                movetail();
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 2;
            obstlocation[0] = snakepos[0][0]+1;
            obstlocation[1] = snakepos[0][1];
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]+1][snakepos[0][1]] = 2;
            snakepos[0][0] = snakepos[0][0]+1;
            if (obstcheck == 0)
                movetail();

        }
        

    }

    else if (direction == 3) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 1)
            movesnake(1);
        else if (snakepos[0][1] == 0) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = 7;
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]][7] = 3;
            snakepos[0][1] = 7;
            if (obstcheck == 0)
                movetail();
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]-1;
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]][snakepos[0][1]-1] = 3;
            snakepos[0][1] = snakepos[0][1]-1;
            if (obstcheck == 0)
                movetail();

        }
        

    }

    else if (direction == 4) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 2)
            movesnake(2);
        else if (snakepos[0][0] == 0) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 4;
            obstlocation[0] = 31;
            obstlocation[1] = snakepos[0][1];
            char obstcheck = checkobstacles(obstlocation);
            game_array[31][snakepos[0][1]] = 4;
            snakepos[0][0] = 31;
            if (obstcheck == 0)
                movetail();
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 4;
            obstlocation[0] = snakepos[0][0]-1;
            obstlocation[1] = snakepos[0][1];
            char obstcheck = checkobstacles(obstlocation);
            game_array[snakepos[0][0]-1][snakepos[0][1]] = 4;
            snakepos[0][0] = snakepos[0][0]-1;
            if (obstcheck == 0)
                movetail();

        }
        

    }




}




