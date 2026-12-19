#ifndef builtin
#define builtin

struct node{
	char *word;
	struct node *next;
};

void likho_fun(struct node *p);

void pwd_fun();

void cd_fun(struct node *start);

void ls_fun(struct node *head);

void animate();

void rm_fun(struct node *start);

#endif
