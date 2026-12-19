//this file consists of the functions
#include <unistd.h> //header for getcwd function for fun_pwd
#include "headot.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h> //header file for waitpid
#include <time.h>
#include <locale.h>
#include <sys/stat.h> //for checking wether a path is file or directory

void delay(long milliseconds)
{
    struct timespec ts;

    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;

    nanosleep(&ts, NULL);
}

void print_slowly(const char *str, long speed)
{
    while (*str)
    {
        // Print complete UTF-8 characters
        int bytes = 1;

        unsigned char c = (unsigned char)*str;

        if (c >= 0xF0) bytes = 4;
        else if (c >= 0xE0) bytes = 3;
        else if (c >= 0xC0) bytes = 2;

        for (int i = 0; i < bytes; i++)
            putchar((unsigned char)str[i]);

        fflush(stdout);
        str += bytes;

        delay(speed);
    }
}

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

void ls_fun(struct node *head){
char *argv[4] = {NULL};
argv[0] = "ls";
if(head->next == NULL){;}
else{
        if(strcmp(head->next->word , "-vistaar") == 0){
		argv[1] = "-l";}
                
	else if(strcmp(head->next->word , "-sab") == 0){
		argv[1] = "-a";
	        }
	else if(strcmp(head->next->word , "-vistaar-sab") == 0){
		argv[1] = "-la";
			}
	else{
		argv[1] = head->next->word;
		struct stat info;
		stat(argv[1] , &info);
		if(S_ISREG(info.st_mode)){
			argv[0] = "cat";} //for showing the contents of file
	}

	if(head->next->next != NULL){
		argv[2] = head->next->next->word;}
}



pid_t pid = fork();

if(pid==0){
	execvp(argv[0] , argv);
}
else if(pid > 0){
	waitpid(pid , NULL , 0);
}
}


void animate(){

	printf("\033[?25l");  // Hide cursor
    setlocale(LC_ALL, "");

    const char *text[] = {
        "██████╗  ███████╗ ██████╗  ██████╗  ████████╗",
        "██╔══██╗ ██╔════╝ ██╔══██╗ ██╔═══██╗ ╚══██╔══╝",
        "██████╔╝ █████╗   ██║  ██║ ██║   ██║    ██║",
        "██╔══██╗ ██╔══╝   ██║  ██║ ██║   ██║    ██║",
        "██║  ██║ ███████╗ ██████╔╝ ╚██████╔╝    ██║",
        "╚═╝  ╚═╝ ╚══════╝ ╚═════╝   ╚═════╝     ╚═╝"
    };

    int rows = sizeof(text) / sizeof(text[0]);

    printf("\n\033[1;93m");

    // Print REDOT character by character
    for (int i = 0; i < rows; i++)
    {
        print_slowly("                                      ", 1);
        print_slowly(text[i], 2);
        printf("\n");

        delay(50);
    }

    delay(50);

    printf("\n\033[1;96m");

    // Print Hindi welcome message
    print_slowly("                                                  में आपका स्वागत है\n", 20);

    printf("\n\033[0m");
    printf("\033[?25h");  // Show cursor


}

void rm_fun(struct node *start){

char *argv[4];
argv[3] = NULL;
argv[0] = "rm";
argv[1] = start->word;
argv[2] = NULL;

		struct stat info;
		stat(start->word , &info);
		if(S_ISDIR(info.st_mode)){
			argv[1] = "-r";
		        argv[2] = start->word;} //for deleting a folder


pid_t pid = fork();

if(pid==0){
	execvp(argv[0] , argv);
}
else if(pid > 0){
	waitpid(pid , NULL , 0);
}
}


