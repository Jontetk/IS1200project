int clocktimeouts = 0;
int difficuilty = 10;
int runtimeouts = 0;
int placeblock = 0;
int olddirection = 2;
int score = 0;

void game_running (int map) {
    clear_board(int map);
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



}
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