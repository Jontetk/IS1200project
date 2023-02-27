#include "snek_2d.h"
int displayx;
int displayy;
int animated_times;

void animate_snake(void) {

}

void draw_other_than_snake (void) {
    for (int gamex = 0; gamex < 32; gamex++) {
        for (int gamey = 0; gamey < 8; gamey++) {
            displayx = gamex*4;
            displayy = gamey*4;
            if (game_array[gamex][gamey] == 0 && gamex != oldsnakepos[1][0]&& gamey != oldsnakepos[1][1])
                display_four_by_four_pattern({displayx,displayy},clearPattern,1);
            else if (game_array[gamex][gamey] == 5) {
                display_four_by_four_pattern({displayx,displayy},clearPattern,1);
                display_four_by_four_pattern({displayx,displayy},blockPattern,0);
            }
            else if (game_array[gamex][gamey] == -1) {
                display_four_by_four_pattern({displayx,displayy},clearPattern,1);
                display_four_by_four_pattern({displayx,displayy},foodPattern,0);
            }
            else if (game_array[gamex][gamey] == -2) {
                display_four_by_four_pattern({displayx,displayy},clearPattern,1);
                display_four_by_four_pattern({displayx,displayy},blockplacerPattern,0);
            }

        }

    }


}