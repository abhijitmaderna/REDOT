#ifndef builtin
#define builtin

struct node{
	char *word;
	struct node *next;
};

void likho_fun(struct node *p);

void pwd_fun();

#endif
