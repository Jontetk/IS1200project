#include <pic32mx.h>

int answer_to_life_the_universe_and_everything();

void delay(int cyc) {
	volatile int i;
	for(i = cyc; i > 0; i--);
}

int timeoutcount = 0;

void switch_handler(void)
{
	PORTECLR = 0b1111;
  if(PORTD & 0b1 << 0)
	PORTESET = 1;
  if(PORTD & 0b1 << 1)
    PORTESET = 2;
  if(PORTD & 0b1 << 2)
    PORTESET = 3;
  if(PORTD & 0b1 << 3)
    PORTESET = 4;
  IFSCLR(0) = 0b1<<19;
}


void time_handler(void)
{
  timeoutcount++;
 
  if(timeoutcount == 10)
    {
    timeoutcount = 0;
    PORTEINV = 0b1 <<7;
   }
  IFSCLR(0) = (0b1<<8); // clear interrupt flag
}
/* Interrupt Service Routine */
void user_isr (void)
{ if(IFS(0)&(0b1<<19))
   switch_handler();
  // if(IFS(0)&(0b1<<8))
    //time_handler();
  
}



int main(void) {
	unsigned int sweep = 0x1;
  TRISDSET = 0b1111 << 0; // set RD[0:3] as inputs
  PORTE = 0;
  
  // T2CON = 0x70; // stop timer 
  // set prescale to 1:256
  // TMR2 = 0x0; // clear timer register
  //PR2 = 0x7A12; // Clock period (timeout) set to 31250 
  // this is the amount to count to reach 100 ms 
  // for this scaling
  asm volatile("ei");
  
  // IECSET(0) = (0b1<<8); // enable interrupt
  // IPCSET(2) = (0x6 << 2 | 0x2);  // set clock interrupt to some priority 
  // IFSCLR(0) = (0b1<<8); // clear interrupt flag

  
  IECSET(0) = 0b1<<19;  // INT 4 (external interrupt) 
  IPCSET(4) = (0x7 << 2 | 0x2) << 24; 
  INTCONSET = 0b1 << 4;
  IFSCLR(0) = 0b1<<19; 
  
  
  
  
// Start the timer & set prescale to 1:256
// T2CON = 0x8070;
	
	/* Set up output pins */
	AD1PCFG = 0xFFFF;  // Set all input pins to Digital (se page 102 on datasheet)
	ODCE = 0x0;		   // Set all E for digital output (see I/O port docs)
	TRISECLR = 0xFF;   // set RE[0:7] to outputs
	
	/* Set up input pins */
	
	// Refer to both board and i/o shield manuals side by side to decode the i/o setups
	
	
	
	for(;;) {
		
		 // lower delay if BTN1 is pushed
	PORTESET = 0b1 <<7;
	}
	
	return 0;
}
