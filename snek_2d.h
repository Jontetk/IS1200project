extern char game_array[32][8]; //Position of objects to be drawn on the screen [x →],[y ↑] Check snek_2d.h for more details
/*
number meaning in gamearray 

negative numbers don't kill the snake positive numbers do

-2 = unplaced block
-1 = food
0 = empty space
1 = snake body moving up
2 = snake body moving right
3 = snake body moving down
4 = snake body moving left
5 = block
*/

extern char blockplacepos[2];

extern char snakepos[2][2]; //Position of head[0] and tail[1]

extern char oldsnakepos[2][2];

extern int game_over;

extern int foodPattern[];

extern int clearPattern[];

extern int blockPattern[];

extern int blockplacerPattern[];

void display_four_by_four_pattern(int coordTopLeft[2],  int pattern[], int mode);

void movesnake (int direction); //moves the snake in the specified direction

void initsnake(void);

void initialize_buttons_and_timers(void);

int get_player_one(void);

int get_player_two(void);