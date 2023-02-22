  # labwork.S
  # Written 2015-2017 by F Lundevall
  # Skeleton file for IS1200/IS1500 lab 1.
  # The macros PUSH and POP are in the public domain.
  # Please add your own code at the end of the file.

  #
  # Please keep the two macros PUSH and POP unchanged
  #
.macro	PUSH reg
	addi	$sp,$sp,-4
	sw	\reg,0($sp)
.endm

.macro	POP reg
	lw	\reg,0($sp)
	addi	$sp,$sp,4
.endm
  #
  # Please add your own code below this line
  #
.global delay
.global hexasc
.global time2string
.global enable_interrupt
hexasc:  # uses $t1 
 	andi $t1, $a0, 0xF
 	addi $t1, $t1, 48
 	ble $t1, 57, lessTen 
 	nop 
	addi $t1, $t1, 7 # add 7 if the $a0 was greater than 10
lessTen:
	move $v0, $t1
	jr $ra
	nop
delay:
	ble $a0, 0, no_delay
	nop
	delay_while_loop:	
		addi $a0, $a0, -1 # decrement ms count
		li $t7, 0 # init var  i for for loop
		li $t8, 8000 # Constant shoud be 200 for the computer used to have 1/s for 1000 ms argument
		delay_for_loop:
			addi $t7, $t7, 1  # i +=1

			bne $t7, $t8, delay_for_loop # while(i>constant)

			nop
			
		bne  $a0, 0, delay_while_loop
		nop
	
	no_delay:
	
	jr $ra
	nop
	
	
time2string: 
# maybe ssave only the ascii time to mem 
	PUSH $ra  # Save return adress
	move $t5, $a0 # save save location for later use & restoration
	
	andi $t6, $a1, 0xFFFF # isolate the first 2 bytes
	li $t2, 0x3 # count loops (start at 3)
	li $t4, 0xF000
	write_hex:
	mul $t3, $t2, 4 # i*4 (used in shifing by a nibble)   $t3 = $t *4
	
	and $a0, $t6, $t4 # isolate the time digit 
	srlv $a0, $a0, $t3  # move digit to lsn
	
	jal hexasc 
	nop
	PUSH $v0 # save hexasc return to stack 
	addi $t2, $t2,-1 # decrement i
	srl $t4, $t4, 0x4 # shift mask to next time digit (left to right)
	bne $t2, -1, write_hex  # run 4 times
	nop
	# the code above part pushes time values in ascii to stack (m1m2s1S2) ( s is second m is minutes)  
	# when recived it is left to right (s2s1m2m1)

	# In t5 we got adress to save to our time

	
	POP $t6
	bne $t6, 0x32, wasnottwo
	li $t6, 0x004F5754
		
	
	
	wasnottwo:

	sw $t6, 4($t5)  # svae second2 to mem 
	
	POP $t4 
	sll $t4,$t4,8  # insert second1
	ori $t4, $t4, 0x3A # insert semicolon
	sll $t4,$t4,8
	POP $t6 
	or $t4,$t4,$t6 # insert min1
	sll $t4,$t4,8
	POP $t6
	or $t4,$t4,$t6 # insert min2
	sw $t4, 0 ($t5) # save second1":"min1:2 to memory
			
	
	
	
	
	
	POP $ra
	move $a0,$t5 
	jr $ra
	nop
	
enable_interrupt:
ei
jr $ra
nop

