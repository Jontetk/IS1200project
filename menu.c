#include "snek_2d.h"
#include <string.h>


//ALL FUNCTIONS (except in string.h) are made by Jonathan and Batuhan 

char optionsMenu[4][16];

int selectedDifficulty = 1;
int selectedLevel =0;
int highscores[3];


char difficultyMenu[4][16];


char level[4][16];


char highscoreMenu[4][16];

/*Function by Batuhan*/
void display_menu(void){
    sprintf(optionsMenu[0], "%s", "Play");
    sprintf(optionsMenu[1], "%s", "Highscore");
    sprintf(optionsMenu[2],"%s", "NOT IMPLEMENTED:");
    sprintf(optionsMenu[3],"%s", "Difficulty");

    sprintf(difficultyMenu[0],"%s", "Difficulty: ");
    sprintf(difficultyMenu[1],"%d", selectedDifficulty);

    sprintf(level[0],"%s", "NOT IMPLEMENTED: ");
    sprintf(level[1],"%d", selectedLevel);

    sprintf(highscoreMenu[0],"%s", "Higscore: ");
    sprintf(highscoreMenu[1],"%d", highscores[0]);
    sprintf(highscoreMenu[2],"%d", highscores[1]);
    sprintf(highscoreMenu[3],"%d", highscores[2]);


    int userPos = 0;
    display_string_update(optionsMenu, userPos);
    while(1){
        if(ponedirection != 0){
            if(ponedirection == 3)
            {
                if(userPos ==3)
                    userPos = 0;
                else
                    userPos++;
                display_string_update(optionsMenu, userPos);
            }
            if(ponedirection == 1)
            {
                if(userPos == 0)
                    userPos = 3;
                else
                    userPos--;
                display_string_update(optionsMenu, userPos);
            }
            ponedirection = 0;
        }
        if(placeblock == 1)
        {   
            if(userPos == 0)
            {
                // START GAME
                placeblock = 0;
                game_running(selectedLevel);
                sprintf(highscoreMenu[0],"%s", "Higscore: ");
                sprintf(highscoreMenu[1],"%d", highscores[0]);
                sprintf(highscoreMenu[2],"%d", highscores[1]);
                sprintf(highscoreMenu[3],"%d", highscores[2]);
                display_string_update(optionsMenu, userPos);
            }
            else if(userPos == 1)
            {
                //Highscore
                placeblock= 0;
                display_string_update(highscoreMenu,10);
                while(1){
                    if(placeblock ==1)
                        break;
                }
                display_string_update(optionsMenu, userPos);
            }
            else if(userPos == 3)
            {   //Difficulty
                placeblock = 0;
                display_string_update(difficultyMenu,1);
                while(1){
                    if(placeblock ==1)
                        break;
                    else if(ponedirection != 0){
                        if(ponedirection == 2)
                        {   
                            if(selectedDifficulty != 10)
                            {
                                selectedDifficulty++;
                            }
                            display_string_update(difficultyMenu, 1);
                        }

                        if(ponedirection == 4)
                        {
                            if(selectedDifficulty != 1)
                            {
                                selectedDifficulty--;
                            }
                            display_string_update(difficultyMenu, 1);
                        }
                        ponedirection = 0;
                    }
                    
                }
                display_string_update(optionsMenu, userPos);
            }

            else if(userPos == 2)
            {
                display_string_update(level,1);
                while(1){
                    if(placeblock ==1)
                        break;
                    else if(ponedirection != 0){
                        if(ponedirection == 2)
                        {   
                            if(selectedLevel != 2)
                            {
                                selectedLevel++;
                            }
                            display_string_update(level, 1);
                        }

                        if(ponedirection == 4)
                        {
                            if(selectedLevel != 1)
                            {
                                selectedLevel--;
                            }
                            display_string_update(level, 1);
                        }
                        ponedirection = 0;
                    }
                    
                }
                display_string_update(optionsMenu, userPos);
            }
        }

    }
}