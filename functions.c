//this file consists of the functions
#include <unistd.h> //header for getcwd function for fun_pwd
#include "builtin.h"
#include <stdio.h>
#include <stdlib.h>


void pwd_fun(){
	char *address = getcwd(NULL , 0);
	printf("%s\n" , address);
	free(address);
}


void likho_fun(struct node *start){
	while(start != NULL){
		printf("%s " , start->word);
		start = start->next;
	}
	printf("\n");
}

