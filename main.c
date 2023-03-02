#include "snek_2d.h"
#include <pic32mx.h>
int ponedirection = 2;
int ptwodirection = 0;
int placeblock = 0;
int olddirection = 2;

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
	display_menu();

	


		

	return 0;
	
}