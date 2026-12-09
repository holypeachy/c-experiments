#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "myalloc.h"

int main(void){
	printf("hello world!\n");
	allocator *gator = new_cator(128 * KiB);
	if (gator == NULL){
		puts("new_cator failed");
		exit(-1);
	}


	// alloc
	errno = 0;
	void *one = pls(gator, 22);
	if (one == NULL) printf("err\n");
	void *two = pls(gator, 64);
	if (two== NULL) printf("err\n");
	void *three = pls(gator, 93);
	if (three == NULL) printf("err\n");
	void *four= pls(gator, 474);
	if (four == NULL) printf("err\n");
	printf("errno: %d\n", errno);

	if (begone(gator, two) != 0){
	    exit(-1);
	}

	pls(gator, 10);
	void *five= pls(gator, 0);
	if (five == NULL) printf("err\n");


	if (free_cator(gator) == -1){
		puts("free_cator failed");
		exit(-1);
	}
	// char temp[256];
	// scanf("%s", temp);
	return 0;
}
