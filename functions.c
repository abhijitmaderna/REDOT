//this file consists of the functions
#include <unistd.h> //header for getcwd function for fun_pwd
#include "builtin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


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

void cd_fun(struct node *start){
	char *path = NULL;
	path = malloc(1024*sizeof(char));
        if(strcmp(start->word , "home") == 0) {
	        chdir(getenv("HOME"));
        }
	    else if (strcmp(start->word , "parent") == 0) {
		    chdir("..");
	    }

        else {
	        char *out = NULL;
        	size_t length = 0;
        	for(out = path ; start != NULL ; start = start->next){
        		length = strlen(start->word);
        		memcpy(out , start->word , length); //this function is used to copy start->word into out pointer
        		out = out + length; //moved the out pointer
        	}
        	*out = '\0'; //added a null character at end
        	chdir(path);
        }
free(path); //freed the memory allocated
}
