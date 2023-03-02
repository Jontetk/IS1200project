#include "snek_2d.h"
int animated_times = 3;

void animate_tail(void) {
    int tailcoords[2];
    if (oldsnakepos[1][0] != snakepos[1][0] || oldsnakepos[1][1] != snakepos[1][1] ) {
        if (oldtaildirection == 1) {
            if (animated_times == 3) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail3Pattern,0);
            }
            else if (animated_times == 2) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail2Pattern,0);
            }
            else if (animated_times == 1) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail1Pattern,0);

            }
            else if (animated_times == 0) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
            display_four_by_four_pattern(tailcoords,clearPattern,1);
            }
        }
        else if (oldtaildirection == 2) {
            if (animated_times == 3) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 2) {
                tailcoords[0] = (oldsnakepos[1][0])*4+1;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 1) {
                tailcoords[0] = (oldsnakepos[1][0])*4+2;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 0) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
            display_four_by_four_pattern(tailcoords,clearPattern,1);
            }

            
        }
        else if (oldtaildirection == 3) {
            if (animated_times == 3) {
                (tailcoords[0] = oldsnakepos[1][0])*4;
                (tailcoords[1] = oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail6Pattern,0);
            }
            else if (animated_times == 2) {
                (tailcoords[0] = oldsnakepos[1][0])*4;
                (tailcoords[1] = oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail5Pattern,0);
            }
            else if (animated_times == 1) {
                (tailcoords[0] = oldsnakepos[1][0])*4;
                (tailcoords[1] = oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
                display_four_by_four_pattern(tailcoords,tail4Pattern,0);

            }
            else if (animated_times == 0) {
                (tailcoords[0] = oldsnakepos[1][0])*4;
                (tailcoords[1] = oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
            }

            
        }
        else if (oldtaildirection == 4) {
            if (animated_times == 3) {
                tailcoords[0] = (oldsnakepos[1][0])*4+1;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 2) {
                tailcoords[0] = (oldsnakepos[1][0])*4-1;  
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 1) {
                tailcoords[0] = (oldsnakepos[1][0])*4-2;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_one_by_four_pattern(tailcoords,oneclearPattern,1);
            }
            else if (animated_times == 0) {
                tailcoords[0] = (oldsnakepos[1][0])*4;
                tailcoords[1] = (oldsnakepos[1][1])*4;
                display_four_by_four_pattern(tailcoords,clearPattern,1);
            }


            
        }

    }



}

void animate_snake(void) {
    int coordToDraw[2];
    coordToDraw[0] = snakepos[0][0]*4;
    coordToDraw[1] = snakepos[0][1]*4;
    display_four_by_four_pattern(coordToDraw,clearPattern,1);
     
    if(game_array[snakepos[0][0]][snakepos[0][1]] == 1) {
        coordToDraw[0] = snakepos[0][0]*4;
        coordToDraw[1] = snakepos[0][1]*4+animated_times;
           
        if (animated_times > 0){

            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times--;
        }
        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 2) {
        coordToDraw[0] = snakepos[0][0]*4-animated_times;
        coordToDraw[1] = snakepos[0][1]*4;
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times--;
        }

        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);

            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 3) {
        coordToDraw[0] = snakepos[0][0]*4;
        coordToDraw[1] = snakepos[0][1]*4-animated_times;
            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);

            animated_times--;
        }
        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 4) {
        coordToDraw[0] = snakepos[0][0]*4+animated_times;
        coordToDraw[1] = snakepos[0][1]*4;
            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times--;
        }

        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(coordToDraw,blockPattern,0);
            
            animated_times = 3;
        }

    }

}

void draw_objects (int with_snake) {
	int coords[2];
	int gamey = 0;
	int gamex = 0;
	for (gamex = 0; gamex < 32; gamex++) {
		for (gamey = 0; gamey < 8 ; gamey++){
			coords[1] = gamey*4;
			coords[0] = gamex*4;
		 	
			if (game_array[gamex][gamey] == -2){
			display_four_by_four_pattern(coords,clearPattern,1);
			display_four_by_four_pattern(coords,blockplacerPattern,0);
			}
			else if (game_array[gamex][gamey] == -1) {
				display_four_by_four_pattern(coords,clearPattern,1);
                display_four_by_four_pattern(coords,foodPattern,0);
			}
            else if (with_snake == 1) {
			    if ((game_array[gamex][gamey] >= 1 && game_array[gamex][gamey] <= 4) || game_array[gamex][gamey] == 5) {
				    display_four_by_four_pattern(coords,blockPattern,0);
			    }
			    else if (game_array[gamex][gamey] == 0) {
				    display_four_by_four_pattern(coords,clearPattern,1);
			    }
            }
            else if (with_snake == 0) {
                if (game_array[gamex][gamey] == 0 && gamex != oldsnakepos[1][0] && gamey != oldsnakepos[1][1]) {
                    display_four_by_four_pattern(coords,clearPattern,1);

                }
                else if (game_array[gamex][gamey] == 5)
                    display_four_by_four_pattern(coords,blockPattern,0);

            }
		}
	}


}