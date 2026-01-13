/*
 * egtn_lib_memoryusage.c
 *
 *  Created on: May 10, 2022
 *      Author: EVERON
 */

#include <egtn_lib_memoryusage.h>
#include "malloc.h"
#include <stdio.h>

#if 1
extern void *_sbrk(ptrdiff_t incr);
extern char _end;
extern char _sdata;
extern char _estack;
extern char _Min_Stack_Size;

//char *ramstart = &_sdata;
//char *ramend = &_estack;
//char *minSP = (char*)(ramend - &_Min_Stack_Size);

uint32_t egtn_lib_memoryusage_getfreeheap()
{
	uint32_t temp = 0;
	char *ramstart = &_sdata;
	char *ramend = &_estack;
	char *minSP = (char*)(ramend - &_Min_Stack_Size);
	  char *heapend = (char*)_sbrk(0);
	  char * stack_ptr = (char*)__get_MSP();
	  struct mallinfo mi = mallinfo();

	  //printf("Total non-mmapped bytes (arena):       %d \r\n",mi.arena);
	  //printf("# of free chunks (ordblks):            %d \r\n",mi.ordblks);
	  //printf("# of free fastbin blocks (smblks):     %d \r\n",mi.smblks);
	  //printf("# of mapped regions (hblks):           %d \r\n",mi.hblks);
	  //printf("Bytes in mapped regions (hblkhd):      %d \r\n",mi.hblkhd);
	  //printf("Max. total allocated space (usmblks):  %d \r\n",mi.usmblks);
	  //printf("Free bytes held in fastbins (fsmblks): %d \r\n",mi.fsmblks);
	  //printf("Total allocated space (uordblks):      %d \r\n",mi.uordblks);
	  //printf("Total free space (fordblks):           %d \r\n",mi.fordblks);
	  //printf("Topmost releasable block (keepcost):   %d \r\n",mi.keepcost);
#if 1
	  printf("RAM Start at:       0x%lx \r\n",(unsigned long)ramstart);
	  printf("Data/Bss end at:    0x%lx \r\n",(unsigned long)&_end);
	  printf("Heap end at:        0x%lx \r\n",(unsigned long)heapend);
	  printf("Stack Ptr end at:   0x%lx \r\n",(unsigned long)stack_ptr);
	  printf("RAM End at:         0x%lx \r\n",(unsigned long)ramend);

	  printf("Heap RAM Used:      %d \r\n",mi.uordblks);
	  printf("Program RAM Used:   %d \r\n",(&_end - ramstart));
	  printf("Stack RAM Used:     %d \r\n",(ramend - stack_ptr));
#endif
	  temp = (((stack_ptr < minSP) ? stack_ptr : minSP) - heapend + mi.fordblks);
#if 1
	  printf("Estimated Free RAM: %ld \r\n",temp);
#endif
	  return temp;
}

#else
uint32_t egtn_lib_memoryusage_getfreeheap()
{
	struct mallinfo s_m;
	uint32_t temp = 0;
	uint32_t temp_arena = 0;
	uint32_t temp_uordblks = 0;

	s_m = mallinfo();

	temp_arena = s_m.arena;
	temp_uordblks = s_m.uordblks;

	temp = temp_arena - temp_uordblks;

	printf("arena : %lu \r\n", s_m.arena);
	printf("ordblks : %lu \r\n", s_m.ordblks);
	printf("smblks : %lu \r\n", s_m.smblks);
	printf("hblks : %lu \r\n", s_m.hblks);
	printf("hblkhd : %lu \r\n", s_m.hblkhd);
	printf("usmblks : %lu \r\n", s_m.usmblks);
	printf("fsmblks : %lu \r\n", s_m.fsmblks);
	printf("uordblks : %lu \r\n", s_m.uordblks);
	printf("fordblks : %lu \r\n", s_m.fordblks);
	printf("keepcost : %lu \r\n", s_m.keepcost);

	return temp;
}

#endif
