#include <pic32mx.h>
#include "snek_2d.h"

int clocktimeouts = 0;
int difficuilty = 10;
int runtimeouts = 0;

int score = 0;
/*Function by Jonathan*/
void game_running (int map) {
    clear_board(map);
    score = 0;
    difficuilty = selectedDifficulty;
	initsnake();
	    
	int update_return = 1;
	while (update_return == 1){
		if(TMR2 == 31250) {
			clocktimeouts += 1;
			TMR2 = 0;
		}
		if (clocktimeouts == difficuilty) {
			clocktimeouts = 0;
			TMR2 = 0;
			update_return = update();

		}

	}
    if (score > highscores[0]) {
        highscores[2] = highscores[1];
        highscores[1] = highscores[0];
        highscores[0] = score;
    }
    else if (score > highscores[1]) {
        highscores[2] = highscores[1];
        highscores[1] = score;
    }
    else if (score > highscores[2]) {
        highscores[2] = score;



    }

}
/*Function by Jonathan*/
int update(void) {
	if (ponedirection == 0) {
		ponedirection = olddirection;
	}
	movesnake(ponedirection);
	if (game_over == 1) {
		return 0;
	}
	while (runtimeouts <= 3) {
		if(TMR2 == 31250) {
			clocktimeouts += 1;
			TMR2 = 0;
		}
		if (clocktimeouts == difficuilty){		
			move_block_placer(ptwodirection,placeblock);
			placeblock = 0;
			ptwodirection = 0;
			animate_snake();
			draw_objects(0);
			display_image();
			runtimeouts += 1;
			clocktimeouts = 0;
		}


	}
	runtimeouts = 0;
	clocktimeouts = 0;
	TMR2 = 0;
	return 1;

}