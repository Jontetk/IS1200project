void initsnake(void);

extern char game_array[32][8]; //Position of objects to be drawn on the screen [x ↑],[y →] Check snake_2d.h for more details
/*
number meaning in gamearray 

negative numbers don't kill the snake positive numbers do

-1 = food
0 = empty space
1 = snake body moving up
2 = snake body moving right
3 = snake body moving down
4 = snake body moving left
5 = block
*/


extern char snakepos[2][2]; //Position of head[0] and tail[1]

void movesnake (int direction); //moves the snake in the specified direction

extern int game_over;