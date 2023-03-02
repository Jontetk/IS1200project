#include "snek_2d.h"
#include <stdio.h>
#include <pic32mx.h>
int ponedirection = 2;
int ptwodirection = 0;


void user_isr (void){
	olddirection  = ponedirection;
	ponedirection = get_player_one();
	ptwodirection = get_player_two();
	if(PORTD &= 0b1 << 7)
		placeblock = 1;
	IFSCLR(0) = 0b1<<19; 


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

		

	return 0;
	
}