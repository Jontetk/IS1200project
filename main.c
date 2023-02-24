//#include <pic32mx.h>
#include "snek_2d.h"
#include <stdio.h>



int main() {
	char array_number_in_game;
	int movementing;
	initsnake();
	for (int i = 0; i < 8;i++) {
		for (int j = 0; j < 32; j++){
			array_number_in_game = game_array[j][i];
			if (array_number_in_game == -1)
				printf(" f ");
			else if (array_number_in_game == 1 || array_number_in_game == 2 || array_number_in_game == 3 || array_number_in_game == 4)
				printf(" %d ",array_number_in_game);
			else if (array_number_in_game == 0)
				printf("   ");
			else 
				printf(" %d ",array_number_in_game);

		}
		printf("\n");
	}
	
	while (game_over == 0){
	scanf("%d",&movementing);
	movesnake(movementing);
	
	for (int i = 0; i < 8;i++) {
		for (int j = 0; j < 32; j++){
			array_number_in_game = game_array[j][i];
			if (array_number_in_game == -1)
				printf(" f ");
			else if (array_number_in_game == 1 || array_number_in_game == 2 || array_number_in_game == 3 || array_number_in_game == 4)
				printf(" %d ",array_number_in_game);
			else if (array_number_in_game == 0)
				printf("   ");
			else 
				printf(" %d ",array_number_in_game);

			
		}
		printf("\n");
	}
	

	}
	printf("You died \n");
	return 0;
}	
