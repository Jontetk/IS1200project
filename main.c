//#include <pic32mx.h>
#include "snek_2d.h"
#include <stdio.h>
#include <pic32mx.h>
int p1direction = 2;
int p2direction = 0;
int clocktimeouts = 0;
int difficuilty = 10;
int runtimeouts = 0;
int placeblock = 0;
int olddirection = 2;

void user_isr (void){
	olddirection  = p1direction;
	p1direction = get_player_one();
	p2direction = get_player_two();
	if(PORTD &= 0b1 << 7)
		placeblock = 1;
	IFSCLR(0) = 0b1<<19; 


}



int update(void) {
	if (p1direction == 0) {
		p1direction = olddirection;
	}
	movesnake(p1direction);
	if (game_over == 1) {
		return 0;
	}
	while (runtimeouts <= 3) {
		if(TMR2 == 31250) {
			clocktimeouts += 1;
			TMR2 = 0;
		}
		if (clocktimeouts == difficuilty){		
			move_block_placer(p2direction,placeblock);
			placeblock = 0;
			p2direction = 0;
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


int main(void) {
	initialize_display();
	initialize_buttons_and_timers();
	clear_board();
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
	display_string("You have perished",0);
	display_string("You have perished",1);
	display_string("You have perished",2);
	display_string("You have perished",3);
	display_string_update();

	return 0;
	
}