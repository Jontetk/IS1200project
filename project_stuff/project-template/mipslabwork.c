/* mipslabwork.c

   This file written 2015 by F Lundevall
   Updated 2017-04-21 by F Lundevall

   This file should be changed by YOU! So you must
   add comment(s) here with your name(s) and date(s):

   This file modified 2017-04-31 by Ture Teknolog 

   For copyright and licensing, see file COPYING */

#include <stdint.h>   /* Declarations of uint_32 and the like */
#include <pic32mx.h>  /* Declarations of system-specific addresses etc */
#include "mipslab.h"  /* Declatations for these labs */

int mytime = 0x5957;
int prime = 1234567;

char textstring[] = "text, more text, and even more text!";


// TODO  g and h allt klart bara kolla frågor och syngga koden lite
// and understand interrupts
int timeoutcount = 0;

/* Interrupt Service Routine */
void user_isr (void){
  timeoutcount++;
 
  if(timeoutcount == 10)
    {
    timeoutcount = 0;
    time2string( textstring, mytime );
    display_string( 3, textstring );
    display_update();
    tick( &mytime );
    
   
    
   }
  IFSCLR(0) = (0b1<<8); // clear interrupt flag
}




void labinit( void )
{
  
    // SET UP UNPUTS AND OUTPUTS HERE:

  int *p = (int*)0xbf886100; // p point  to TRISE
  *p = *p & 0xFF00; // SET  RE[0:7] to 1

  int *ptr = (int*)0xbf886110; // PORTE
  *ptr = 0; // init to zero

  TRISDSET = 0b1111111 << 5; // set RD[5:11] as inputs

  T2CON = 0x70; // stop timer 
  // set prescale to 1:256
  TMR2 = 0x0; // clear timer register
  PR2 = 0x7A12; // Clock period (timeout) set to 31250 
  // this is the amount to count to reach 100 ms 
  // for this scaling
  enable_interrupt();
  
  IECSET(0) = (0b1<<8); // enable interrupt
  IPCSET(2) = (0x7 << 2 | 0x3);  // set clock interrupt to highest priority 
  IFSCLR(0) = (0b1<<8); // clear interrupt flag
  
  

  
  
  
// Start the timer & set prescale to 1:256
  // T2CON = 0x8070;

  return;
}

void led_ticks(void)
{
  int *ptr = (int*)0xbf886110; // PORTE
  *ptr += 1; // Increment 
}

 


void labwork( void ) {
 
 prime = nextprime( prime );
 display_string( 0, itoaconv( prime ) );
 display_update();
quicksleep(10);
 quicksleep(1000000000000000000000);
 IFSSET(0) = (0b1<<8); // set interrupt flag
}


