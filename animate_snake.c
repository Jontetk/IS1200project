#include "snek_2d.h"
#include <pic32mx.h>
int animated_times = 3;

void animate_tail(void) {

    if (oldsnakepos[1][0] != snakepos[1][0] || oldsnakepos[1][1] != snakepos[1][1] ) {
        if (oldtaildirection == 1) {
            if (animated_times == 3) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail6Pattern,0);
            }
            else if (animated_times == 2) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail5Pattern,0);
            }
            else if (animated_times == 1) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail4Pattern,0);

            }
            else if (animated_times == 0) {
            display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
            }
        }
        else if (oldtaildirection == 2) {
            if (animated_times == 3) {
                display_one_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 2) {
                display_one_by_four_pattern(oldsnakepos[1][0]+1,oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 1) {
                display_one_by_four_pattern(oldsnakepos[1][0]+2,oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 0) {
            display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
            }

            
        }
        else if (oldtaildirection == 3) {
            if (animated_times == 3) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail3Pattern,0);
            }
            else if (animated_times == 2) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail2Pattern,0);
            }
            else if (animated_times == 1) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],tail1Pattern,0);

            }
            else if (animated_times == 0) {
            display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
            }

            
        }
        else if (oldtaildirection == 4) {
            if (animated_times == 3) {
                display_one_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 2) {
                display_one_by_four_pattern(oldsnakepos[1][0]-1,oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 1) {
                display_one_by_four_pattern(oldsnakepos[1][0]-2,oldsnakepos[1][1],oneclearPattern,1);
            }
            else if (animated_times == 0) {
                display_four_by_four_pattern(oldsnakepos[1][0],oldsnakepos[1][1],clearPattern,1);
            }


            
        }

    }



}

void animate_snake(void) {
    display_four_by_four_pattern(snakepos[0][0]*4,snakepos[0][1]*4,clearPattern,1);
    if(game_array[snakepos[0][0]][snakepos[0][1]] == 1) {

            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4+animated_times,snakepos[0][1]*4,blockPattern,0);
            
            animated_times--;
        }
        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4+animated_times,snakepos[0][1]*4,blockPattern,0);
            
            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 2) {

            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4,snakepos[0][1]*4-animated_times,blockPattern,0);
            
            animated_times--;
        }

        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4,snakepos[0][1]*4-animated_times,blockPattern,0);

            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 3) {

            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4-animated_times,snakepos[0][1]*4,blockPattern,0);

            animated_times--;
        }
        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4-animated_times,snakepos[0][1]*4,blockPattern,0);
            
            animated_times = 3;
        }

    }
    else if(game_array[snakepos[0][0]][snakepos[0][1]] == 4) {

            
        if (animated_times > 0){
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4,snakepos[0][1]*4+animated_times,blockPattern,0);
            
            animated_times--;
        }

        else if (animated_times == 0) {
            animate_tail();
            display_four_by_four_pattern(snakepos[0][0]*4,snakepos[0][1]*4+animated_times,blockPattern,0);
            
            animated_times = 3;
        }

    }
    

}

void draw_objects (int draw_snake) {
    int gamex;
    int gamey;
    for (gamex = 0; gamex < 32; gamex++) {
        for (gamey = 0; gamey < 8; gamey++) {   
             if (game_array[gamex][gamey] == 5) 
                display_four_by_four_pattern(gamex*4,gamey*4,blockPattern,0);

            else if (game_array[gamex][gamey] == -1) {
                display_four_by_four_pattern(gamex*4,gamey*4,clearPattern,1);
                display_four_by_four_pattern(gamex*4,gamey*4,foodPattern,0);
            }
            else if (game_array[gamex][gamey] == -2) {
                display_four_by_four_pattern(gamex*4,gamey*4,clearPattern,1);
                display_four_by_four_pattern(gamex*4,gamey*4,blockplacerPattern,0);
            }
            else if (draw_snake == 1) {
                if (game_array[gamex][gamey] == 0)
                    display_four_by_four_pattern(gamex*4,gamey*4,clearPattern,1);
                else if (game_array[gamex][gamey] >= 1 && game_array[gamex][gamey] <= 4)
                    display_four_by_four_pattern(gamex*4,gamey*4,blockPattern,0);

            }
            else if (game_array[gamex][gamey] == 0 && gamex != oldsnakepos[1][0]&& gamey != oldsnakepos[1][1])
                display_four_by_four_pattern(gamex*4,gamey*4,clearPattern,1);

        }

    }


}