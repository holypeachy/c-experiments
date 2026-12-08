#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "myalloc.h"

int main(void){
	printf("hello world!\n");
	allocator *gator = new_cator(sizeof(uint8_t)*65536);
	if (gator == NULL){
		puts("new_cator failed");
		exit(-1);
	}

	// alloc
	pls(gator, 22);
	
	if (free_cator(gator) == -1){
		puts("free_cator failed");
		exit(-1);
	}
	char temp[256];
	scanf("%s", temp);
	return 0;
}
