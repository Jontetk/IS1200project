#include "snek_2d.h"
#include <string.h>

char optionsMenu[4][16];

int selectedDifficulty;
int selectedLevel;
int highscores[3];

sprintf(optionsMenu[0], "%s", "Play");
sprintf(optionsMenu[1], "%s", "Highscore");
sprintf(optionsMenu[2],"%s", "Level");
sprintf(optionsMenu[3],"%s", "Difficulty");

char difficultyMenu[2][16];
sprintf(difficultyMenu[0],"%s", "Difficulty: ");
sprintf(difficultyMenu[1],"%d", selectedDifficulty);

char level[2][16];
sprintf(level[0],"%s", "Level: ");
sprintf(level[1],"%d", selectedLevel);

char highscoreMenu[4][16];
sprintf(highscoreMenu[0],"%s", "Higscore: ");
sprintf(highscoreMenu[1],"%d", highscores[0]);
sprintf(highscoreMenu[2],"%d", highscores[1]);
sprintf(highscoreMenu[3],"%d", highscores[2]);

void display_menu(void){
    int userPos = 0;
    while(1){
        display_string_update(optionsMenu, userPos);
        if(ponedirection != 0){
            userPos = ponedirection;
        }

    }
}