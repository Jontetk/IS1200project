#include "snek_2d.h"
#include <pic32mx.h> // include chiptkit definitions



/* Function by Batuhan*/
void initialize_buttons_and_timers(void){

    //  AD1PCFG = 0xFFFF;// set all ins to digital

    // SETUP POTENTIOMETER in RB2

    AD1PCFG = ~(1 << 2); // make analog 
	TRISBSET = (1 << 2); // set as input
    



    //TODO INITIALIZE INPUTS & CLOCK AND INTERRUPTS RELATED TO THEM

    // INITIALIZE EXTERNAL INPUTS for Player inputs
    // OC1 to OC4 corresponds RD[0-3]
    // set the oc[1-4] to digital 
    TRISDSET = 0b1111 <<0;
    //switches[1-3] correspond to RD[8-10]
    TRISDSET = 0b111 <<8;
    // button 1 is on 
    TRISFSET = 0b1 << 1;
 
    // INITIALIZE INTERNAL INPUTS to be used as select and pause 
	// button 3 adn 4 is on RD[6-7]
    TRISDSET = 0b11 <<6;
   

    // INITIALIZE TIMER
    T2CON = 0x60; // stop timer 
    // set prescale to 1:256
    TMR2 = 0x0; // clear timer register
    //PR2 = 0x7A12; // Clock period (timeout) set to 31250 
    T2CON = 0x8060;
    //Start the timer & set prescale to 1:64

    TRISECLR = 0xFF;


    // INITALIZE INTERRUPTS

    IECSET(0) = 0b1<<19;  // INT 4 (external interrupt) corresponds to SW4
    INTCONSET = 0b1 <<4;  // set to trigger at rising edge
    IPCSET(4) = (0x7 << 2 | 0x2) << 24; //Priority and subpriority
    IFSCLR(0) = 0b1<<19; 
    asm volatile("ei"); // Enable interrupts
     
}



/* Returns numbers corresponding to the direction that player 1 should move */
/* Function by Batuhan*/
int get_player_one(void){
    int direction;
    if(PORTD &= 0b1 <<0) // OC1 is used as up
        direction = 1;
    else if(PORTD &= 0b1 <<1) // OC2 is used right
        direction = 2;
    else if(PORTD &= 0b1 <<2) //OC3 is used as down
        direction = 3;
    else if(PORTD &= 0b1 <<3) //OC4 is used left
        direction = 4;
    return direction;
}

/* Returns numbers corresponding to the direction that player 2 should move*/
/* Function by Batuhan*/
int get_player_two(void){
    int direction2;
    if(PORTF &= 0b1 << 1 ) // BUTTON 1 is used as up
        direction2 = 1;
    else if(PORTD &= 0b1 << 8) // SW1 is used as right
        direction2 = 2;
    else if(PORTD &= 0b1 <<9) // SW2 is used as down
        direction2 = 3;
    else if(PORTD &= 0b1 <<10) // SW3 is used left
        direction2 = 4;
    return direction2;
}
