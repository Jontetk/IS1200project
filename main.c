//#include <pic32mx.h>
#include "snake_2d.h"
#include <stdio.h>

int main() {
	int movementing;
	initsnake();
	for (int i = 7; i >= 0;i--) {
		for (int j = 0; j < 32; j++){
			printf(" %d ",game_array[j][i]);
		}
		printf("\n");
	}
	game_array[1][1] = 5;
	while (1){
	scanf("%d",&movementing);
	movesnake(movementing);
	for (int i = 7; i >= 0;i--) {
		for (int j = 0; j < 32; j++){
			printf(" %d ",game_array[j][i]);
		}
		printf("\n");
	}

	}
	return 0;
}	
