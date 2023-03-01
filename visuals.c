#include <pic32mx.h>
#include <stdint.h>
#include "snek_2d.h"


int foodPattern[] = {0b0110,0b1111, 0b1101, 0b0110};
int clearPattern[] = {0b0000,0b0000,0b0000,0b0000};
int blockPattern[] ={0b1111,0b1111,0b1111,0b1111};
int blockplacerPattern[] = {0b1111,0b1001,0b1001,0b1111};
int oneclearPattern[] = {0b0000};
int tail1Pattern[] = {0b0001,0b0001,0b0001,0b0001};
int tail2Pattern[] = {0b0011,0b0011,0b0011,0b0011};
int tail3Pattern[] = {0b0111,0b0111,0b0111,0b0111};
int tail4Pattern[] = {0b1000,0b1000,0b1000,0b1000};
int tail5Pattern[] = {0b1100,0b1100,0b1100,0b1100};
int tail6Pattern[] = {0b1110,0b1110,0b1110,0b1110};

 





/*
this code section is inspired from funktionen OledFillRect() från https://github.com/chipKIT32/thirdpartylibraries/blob/master/IOShieldOled/utility/OledGrph.c

Funtion Name: display_rectangle(int[] coordTopLeft, int[] coordBottomRightint pattern[],int mode)
Arguments: coordTopLeft = top left corner of rectangle to be drawn, coordBottomRight= botttom right corner of rectangle to be drawn
Mode argument defines the draw mode. 0 is or and 1 is and. And empty pattern may be passed with mode=1 to clear an area.
Utility: draws the given pattern between the two given corner coordinates. How it applies the pattern depends on the mode setting.

REMEBER: ORIGO is on top left corner of screen. (x increases as you go to right and y as you go to down)
*/

// FIXED TO DISPLAY PATTERNS AND ERASE AREAS PRORPERLY

// 

void display_pattern(int coordTopLeft[2] , int coordBottomRight[2], int pattern[],int mode){	
	int xLeft = coordTopLeft[0];
	int xRight = coordBottomRight[0];
	int yTop = coordTopLeft[1];
	int yBottom = coordBottomRight[1];

	int imageHeight = yBottom-yTop;

	int top = 1;
	uint8_t* pLeft; 
	uint8_t maskPattern;
	int patternNum = 0;
	int imagePattern;

	
	while(yTop <= yBottom )
	{	
		patternNum = 0;
		xLeft = coordTopLeft[0];
		pLeft = &displayBuffer[(yTop/8)*128 +xLeft]; // the starting point of the rectangle's line

		maskPattern = (1 << (yTop & 0x07)) -1; // mask to protect the lower bits in memory
		if ((yTop/8) == (yBottom/8)) // check if both top and bottom within same byte

			// this mask corresponds to -2^(n+1) where n is the decimal representation of last 3 bits of yBottom
			maskPattern  |= ~((1 << ((yBottom&0x07)+1)) - 1);     // works but understand why this mask works???
		

		

		while (xLeft <= xRight ){
			// TODO 
			// maybe set patternNum back to zero when its lenghth-1 is reached??

			if(yTop/8 != yBottom/8)
				imagePattern = pattern[patternNum]; 
			else
				imagePattern = pattern[patternNum] >> (3-(yBottom&0x07)) ; // shift up the pattern to mask it correctly
			if(top)
				imagePattern =pattern[patternNum]<< ((yTop&0x07)) ;
			

			// operate based on mode: 0 is or , 1 is and
			if (mode == 0)
				*pLeft |= (~(maskPattern))& imagePattern;
			else if(mode == 1)
				*pLeft &= ((maskPattern));
			else
				*pLeft |= (~(maskPattern))& imagePattern;
			
			xLeft++; 
			pLeft++;
			patternNum++;

		}

		yTop = 8*((yTop/8)+1); // get to the next 8 byte y column  
		top = 0;

	}
}



/*
Similar to display pattern but only draws 4x4 areas. 
*/
void display_four_by_four_pattern(int coordTopLeft[2],  int pattern[], int mode){
	


	int coordBottomRight[2];
	coordBottomRight[0] = coordTopLeft[0]+3;
	coordBottomRight[1] = coordTopLeft[1]+3;
	display_pattern(coordTopLeft, coordBottomRight, pattern, mode);

}

void display_one_by_four_pattern(int coordTopLeft[2],  int pattern[], int mode){
	


	int coordBottomRight[2];
	coordBottomRight[0] = coordTopLeft[0]+3;
	coordBottomRight[1] = coordTopLeft[1];
	display_pattern(coordTopLeft, coordBottomRight, pattern, mode);

}

