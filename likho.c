//this file consists of the function likho
#include "builtin.h"
#include <stdio.h>

void likho_fun(struct node *start){
	while(start != NULL){
		printf("%s " , start->word);
		start = start->next;
	}
	printf("\n");
}

