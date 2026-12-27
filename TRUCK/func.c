#include<stdio.h>
#include<stdlib.h>

#define MAXV 120
#define MINV 60

typedef int category;
#define FRAGILE -1
#define NORMAL 0
#define PRECISION 1

typedef char* string;

typedef struct node{
	string id;
	float m;
	float limit;
	category type;
	struct node* next;
}node;

int len = 0;
float load = 0;
float speed = 0;

/* init list

the headnode is dummy,which does not store datas. */
node* InitList() {
	node* headnode = (node*)malloc(sizeof(node));
	if (!headnode) { printf("Failed to initialize\n");return NULL; }

	headnode->next = NULL;
	return headnode;
}

/* print truck's status */
void PrintTruckStatus() {

}

/* print goods' information */
void PrintGoodsInfo() {

}