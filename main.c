#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headot.h"
#include <unistd.h> //for functions like fork() and execvp() 

int main(){
struct node *head = NULL;
struct node *tail = NULL;
char *line = NULL;
size_t cap = 0;
int welcome = 0;
animate();
while(1){

printf("redot >>> "); //just formatting the prompt
fflush(stdout);

ssize_t len = getline(&line , &cap , stdin); //taking the command as input
if(len == -1){printf("\n"); break; } //if getline got an error

if(*(line +len -1) == '\n')
*(line +len-1) = '\0'; //removing the \n character from the end

//parsing the string or the whole command

const char delimitors[] = {" \t\n"};

// this is the process of tokenisation words

char *token = strtok(line , delimitors);
while(token != NULL){
	struct node *newnode = malloc(sizeof(struct node));
	newnode -> word = token;
	newnode -> next = NULL;
	if(head == NULL){
		head = newnode;
		tail = newnode;
	}
	else{
		tail->next = newnode;
		tail = newnode;
	}
token = strtok(NULL , delimitors);
}
//tokenisation done

if(head != NULL){
if(strcmp(head->word , "likho") == 0){likho_fun(head->next);} //echo

if(strcmp(head->word , "khatam") == 0){printf("REDOT उपयोग करने के लिए धन्यवाद") ;break;} //exit
if(strcmp(head->word , "sada_adda") == 0){pwd_fun();}         //pwd
if((strcmp(head->word , "folder") == 0) &&(strcmp(head->next->word , "badlo") == 0)){cd_fun(head->next->next);} //cd
if(strcmp(head->word , "dikhao") == 0){ls_fun(head);} //ls all files and directories //this is also used for cat
if(strcmp(head->word , "delete") == 0){rm_fun(head->next);} //deleting some file or directory
}

//resetting
head = NULL;
tail = NULL;

}
//exited while loop 

free(line); //freeing the memory at the end
struct node *temp = head;
while(temp != NULL){
	head = head->next;
	free(temp);
	temp = head;}
return 0;
}
