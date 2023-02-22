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
#include <string.h>
 
int external_int_mask = 0b1000100010001 << 7;

int mytime = 0x5957;
int prime = 1234567;

char textstring[] = "text, more text, and even more text!";



int timeoutcount = 0;

void switch_handler(void)
{
  char direction[10];
  if(IFS(0) & 0b1<<7)
    display_string(2, "UP");
  if(IFS(0) & 0b1<<11)
    display_string(2, "DOWN");
  if(IFS(0) & 0b1<<15)
    display_string(2, "LEFT");
  if(IFS(0) & 0b1<<19)
    display_string(2, "RIGHT");
  
  // display_string(1, direction);
  
  IFSCLR(0) = external_int_mask;
}

void time_handler(void)
{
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
/* Interrupt Service Routine */
void user_isr (void)
{ if(IFS(0)&(external_int_mask))
    switch_handler();
  if(IFS(0)&(0b1<<8))
    time_handler();
  
}



/* Lab-specific initialization goes here */

/* Set up RE as inputs using yourn onw pointer   
Remember: TRISE has address 0xbf886100 */

/* Initialize PORTE to 0 using pointers*/

void labinit( void )
{


  int *p = (int*)0xbf886100; // p point  to TRISE
  *p = *p & 0xFF00; // SET  RE[0:7] to 1

  int *ptr = (int*)0xbf886110; // PORTE
  *ptr = 0; // init to zero

  TRISDSET = 0b1111 << 8; // set RD[8:11] as inputs
  PORTDSET = 0;
  T2CON = 0x70; // stop timer 
  // set prescale to 1:256
  TMR2 = 0x0; // clear timer register
  PR2 = 0x7A12; // Clock period (timeout) set to 31250 
  // this is the amount to count to reach 100 ms 
  // for this scaling
  // enable_interrupt();
  asm volatile("ei");
  
  IECSET(0) = (0b1<<8); // enable interrupt
  IPCSET(2) = (0x6 << 2 | 0x2);  // set clock interrupt to some priority 
  IFSCLR(0) = (0b1<<8); // clear interrupt flag

  
  IECSET(0) = external_int_mask; 
  IPCSET(1) = (0x7 << 2 | 0x2) << 24; // Set interrupt priority for External interrupts 1 to 4 (correspond to swithes)
  IPCSET(2) = (0x7 << 2 | 0x2) << 24; 
  IPCSET(3) = (0x7 << 2 | 0x2) << 24; 
  IPCSET(4) = (0x7 << 2 | 0x2) << 24; 
  IFSCLR(0) = external_int_mask; 
  
  
  
// Start the timer & set prescale to 1:256
T2CON = 0x8070;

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

 
}


