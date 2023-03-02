#include "snek_2d.h"
#include <stdlib.h>
#include <pic32mx.h>

void *stdout = (void *) 0;
int oldtaildirection;
char blockplacepos[2]; 
char snakepos[2][2];
char oldsnakepos[2][2];
char game_array[32][8];
int game_over;
char placedblockplacers[5][2];
int number_of_blockplacers = 1;
/*Function by Jonathan*/
void clear_board() {
    int i;
    int j;
    for (i = 0; i < 32; i++){
        for (j = 0; i < 8; i++)
            game_array[i][j] = 0;
    }


}
/*Function by Jonathan*/
void generate_food(void) {
    srand(TMR2*selectedDifficulty*highscores[0]);
    int randx = rand() % 31;
    int randy = rand() % 7;
    while(game_array[randx][randy] != 0 || (randx == oldsnakepos[1][0] && randy == oldsnakepos[1][1])){
        randx = rand() % 31;
        randy = rand() % 7;
    }
    game_array[randx][randy] = -1;


}
/*Function by Jonathan*/
generate_block_placer(void) {
    srand(TMR2*selectedDifficulty*highscores[0]);
    int randx = rand() % 31;
    int randy = rand() % 7;
    while(game_array[randx][randy] != 0 || (randx == oldsnakepos[1][0] && randy == oldsnakepos[1][1])){
        randx = rand() % 31;
        randy = rand() % 7;
    }
    game_array[randx][randy] = -2;
    blockplacepos[0] = randx;
    blockplacepos[1] = randy;


}


/*Function by Jonathan*/
void initsnake (void){

    game_over = 0;
    int i;
    for (i = 14; i <= 17; i++)
        game_array[i][4] = 2;
    snakepos[0][0] = 17;
    snakepos[0][1] = 4;
    snakepos[1][0] = 14;
    snakepos[1][1] = 4;
    generate_food();
    generate_block_placer();
    draw_objects(1);
    display_image();




}
/*Function by Jonathan*/
void movetail (void) {       
        
        if (game_array[snakepos[1][0]][snakepos[1][1]] == 1) {
            if (snakepos[1][1] == 0) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][1] = 7;                
            }
            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][1] = snakepos[1][1]-1;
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
            if (snakepos[1][1] == 7) {
                game_array[snakepos[1][0]][snakepos[1][1]] =0;
                snakepos[1][1] = 0;                
            }
            else {
            game_array[snakepos[1][0]][snakepos[1][1]] =0;
            snakepos[1][1] = snakepos[1][1]+1;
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
/*Function by Jonathan*/
void checkobstacles (char obstloc[]){
    if (game_array[obstloc[0]][obstloc[1]] != -1)
        movetail();
    else if (game_array[obstloc[0]][obstloc[1]] == -2){
        generate_block_placer();
        score += selectedDifficulty*2;
    }

    else {
        generate_food();
        score += selectedDifficulty;
    }

    if (game_array[obstloc[0]][obstloc[1]] > 0)
            game_over = 1;

   
        
   


}
/*Function by Jonathan*/
void movesnake (int direction){
    oldtaildirection = game_array[snakepos[1][0]][snakepos[1][1]];
    oldsnakepos[0][0] = snakepos[0][0];
    oldsnakepos[0][1] = snakepos[0][1];
    oldsnakepos[1][0] = snakepos[1][0];
    oldsnakepos[1][1] = snakepos[1][1];

    char obstlocation[2];
    if (direction == 1) {
        if (game_array[snakepos[0][0]][snakepos[0][1]] == 3)
            movesnake(3);
        else if (snakepos[0][1] == 0) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 1;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = 7;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][7] = 1;
                snakepos[0][1] = 7;

            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 1;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]-1;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][snakepos[0][1]-1] = 1;
                snakepos[0][1] = snakepos[0][1]-1;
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
        else if (snakepos[0][1] == 7) {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = 0;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][0] = 3;
                snakepos[0][1] = 0;
            }
        }
        else {
            game_array[snakepos[0][0]][snakepos[0][1]] = 3;
            obstlocation[0] = snakepos[0][0];
            obstlocation[1] = snakepos[0][1]+1;
            checkobstacles(obstlocation);
            if (game_over == 0) {
                game_array[snakepos[0][0]][snakepos[0][1]+1] = 3;
                snakepos[0][1] = snakepos[0][1]+1;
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
/*Function by Jonathan*/
int checkblockobstacles (char obstloc[]){
    if (game_array[obstloc[0]][obstloc[1]] != 0 || (obstloc[0] == oldsnakepos[1][0]&& obstloc[1]== oldsnakepos[1][1])) 
        return 0;
    else 
        return 1;
        
}
/*Function by Jonathan*/
void move_block_placer(int direction,int placeblock) {
    if(placeblock == 1){
        if (number_of_blockplacers == 5) {
            game_array[placedblockplacers[4][0]][placedblockplacers[4][1]] = 0;
            number_of_blockplacers = 4;
        }
        int i;
        for (i = 4; i > 0; i--) {
            placedblockplacers[i][0] = placedblockplacers[i-1][0];
            placedblockplacers[i][1] = placedblockplacers[i-1][1];
        }
        placedblockplacers[0][0] = blockplacepos[0];
        placedblockplacers[0][1] = blockplacepos[1];


        game_array[blockplacepos[0]][blockplacepos[1]] = 5;
        generate_block_placer();
    }
    char obstlocation[2];
    int obstacle;

    if (direction == 1) {
        if (blockplacepos[1] == 0) {
            obstlocation[0] = blockplacepos[0];
            obstlocation[1] = 7;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][0] = 0;
                game_array[blockplacepos[0]][7] = -2;
                blockplacepos[1] = 7;

            }
        }
        else {
            obstlocation[0] = blockplacepos[0];
            obstlocation[1] = obstlocation[1]-1;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][blockplacepos[1]] = 0;
                game_array[blockplacepos[0]][blockplacepos[1]-1] = -2;
                blockplacepos[1] = blockplacepos[1]-1;

            }


        }
    }
    else if (direction == 2) {
        if (blockplacepos[0] == 31) {
            obstlocation[1] = blockplacepos[1];
            obstlocation[0] = 0;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[31][blockplacepos[1]] = 0;
                game_array[0][blockplacepos[1]] = -2;
                blockplacepos[0] = 0;

            }
        }
    
        else {
            obstlocation[1] = blockplacepos[1];
            obstlocation[0] = obstlocation[0]+1;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][blockplacepos[1]] = 0;
                game_array[blockplacepos[0]+1][blockplacepos[1]] = -2;
                blockplacepos[0] = blockplacepos[0]+1;

            }
        }
    }
    else if (direction == 3) {
        if (blockplacepos[1] == 7) {
            obstlocation[0] = blockplacepos[0];
            obstlocation[1] = 0;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][7] = 0;
                game_array[blockplacepos[0]][0] = -2;
                blockplacepos[1] = 0;

            }
        }
        else {
            obstlocation[0] = blockplacepos[0];
            obstlocation[1] = obstlocation[1]+1;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][blockplacepos[1]] = 0;
                game_array[blockplacepos[0]][blockplacepos[1]+1] = -2;
                blockplacepos[1] = blockplacepos[1]+1;

            }


        }

    }
    else if (direction == 4) {
        if (blockplacepos[0] == 0) {
            obstlocation[1] = blockplacepos[1];
            obstlocation[0] = 31;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[0][blockplacepos[1]] = 0;
                game_array[31][blockplacepos[1]] = -2;
                blockplacepos[0] = 31;

            }
        }
        else {
            obstlocation[1] = blockplacepos[1];
            obstlocation[0] = obstlocation[0]-1;
            obstacle = checkblockobstacles(obstlocation);
            if (obstacle == 1) {
                game_array[blockplacepos[0]][blockplacepos[1]] = 0;
                game_array[blockplacepos[0]-1][blockplacepos[1]] = -2;
                blockplacepos[0] = blockplacepos[0]-1;
                }
        }
    
    }
}


