#ifndef snek_2d_h
#define snek_2d_h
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

extern int oneclearPattern[];

extern int oldtaildirection;

extern int tail1Pattern[];

extern int tail2Pattern[];

extern int tail3Pattern[];

extern int tail4Pattern[];

extern int tail5Pattern[];

extern int tail6Pattern[];

void display_pattern(int coordTopLeft[2] , int coordBottomRight[2], int pattern[],int mode);

void draw_objects (int draw_snake);

void animate_snake(void);

void display_four_by_four_pattern(int displaypatternx,int displaypatterny,  int pattern[], int mode);

void display_one_by_four_pattern(int displaypatternx,int displaypatterny, int pattern[], int mode);

void initialize_display(void);

void display_image(void);

void display_string(int line, char *s);

void display_string_update(void);

void movesnake (int direction); //moves the snake in the specified direction

void move_block_placer(int direction);

void initsnake(void);

void clear_board(void);

void initialize_buttons_and_timers(void);

int get_player_one(void);

int get_player_two(void);

#endif