#include "snek_2d.h"
#include <string.h>

char options[4][16];
int selected_difficulty;
int selected_level;

sprintf(options[0], "%s", "Play");
sprintf(options[1], "%s", "Highscore");
sprintf(options[2],"%s", "Level");
sprintf(options[3],"%s", "Difficulty");

char difficulty[2][16];
sprintf(difficulty[0],"%s", "Difficulty: ");
sprintf(difficulty[1],"%d", selected_difficulty);

char level[2][16];
sprintf(level[0],"%s", "Level: ");
sprintf(difficulty[1],"%d", selected_level);