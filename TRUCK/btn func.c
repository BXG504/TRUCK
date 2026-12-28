#include "raylib.h"
#include "raygui.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

#define MAX_INPUT_CHARS 16

#define MAXV 120
#define MINV 60
#define CAPACITY 1000

typedef int category;
#define FRAGILE -1
#define NORMAL 0
#define PRECISION 1

typedef int order;
#define INCREASING 1
#define DECLINING -1

typedef int attribute;
#define CLASS -1
#define LIMIT 0
#define MASS 1

typedef struct node{
	char id[MAX_INPUT_CHARS + 1];
	float m;
	float limit;
	category type;
	struct node* next;
}node;

int len = 0;
float load = 0;
float speed = 120;

/*--------------------list--------------------*/

/* init list

the headnode is dummy,which does not store datas. */
node* InitList() {
	node* headnode = (node*)malloc(sizeof(node));
	if (!headnode) { printf("WARNING : Failed to initialize\n");return NULL; }

	headnode->next = NULL;
	return headnode;
}

/* print goods' information */
void PrintGoodsInfo() {

}

/* find

return the prev node before the target node,
and correct the speed at the same time. */
node* find(node* head, char id) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	bool isfind = false;
	node* prev = head;
	node* curr = head->next;
	speed = 120;
	while (curr) {
		if (strcmp(prev->next->id, id) == 0) isfind = true;
		if (strcmp(prev->next->id, id) != 0) speed = min(speed, curr->limit);
		curr = curr->next;
		if (!isfind) prev = prev->next;
	}
	if (!isfind) { printf("nonexistence");return NULL; }
	return prev;
}

/* insert

insert after headnode */
void insert(node* head,char dest,float m,float limit,category type) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }

	load += m;
	speed = min(speed, limit);
	len++;

	node* new = (node*)malloc(sizeof(node));
	strcpy_s(new->id, (unsigned)sizeof(new->id), dest);
	new->m = m;
	new->limit = limit;
	new->type = type;
	new->next = head->next;
	head->next = new;
}

/* modify */
void modify(node* head, char old_id, char new_id, float m, float limit, category type) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	
	node* prev = find(head, old_id);
	if (!prev)return;
	
	speed = min(speed, limit);
	load = load - prev->next->m + m;

	strcpy_s(prev->next->id, (unsigned)sizeof(prev->next->id), new_id);
	prev->next->m = m;
	prev->next->limit = limit;
	prev->next->type = type;
}

/* delete */
void del(node* head, char id) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	
	node* prev = find(head, id);
	if (!prev)return;
	
	load -= prev->next->m;
	len--;

	prev->next = prev->next->next;
	free(prev->next);
}

/* sort 

mergesort,opt order and attribute */
node* Merge(node* a, node* b, order how, attribute which) {
	if (!a) return b;
	if (!b) return a;
	// ByClass
	if (which == CLASS) { 
		if (how == INCREASING) {
			if (a->type <= b->type) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == DECLINING) {
			if (a->type >= b->type) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
	}
	// ByLimit
	if (which == LIMIT) { 
		if (how == INCREASING) {
			if (a->limit <= b->limit) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == DECLINING) {
			if (a->limit >= b->limit) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
	}
	// ByMass
	if (which == MASS) { 
		if (how == INCREASING) {
			if (a->m <= b->m) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == DECLINING) {
			if (a->m >= b->m) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
	}

}

node* MergeSort(node* head, order how, attribute which) {
	if (!head || !head->next || !head->next->next) return;

	// find the mid with two index
	node* slow = head->next;
	node* fast = head->next->next;
	while (fast && fast->next) {
		slow = slow->next;
		fast = fast->next->next;
	}
	// take two parts apart
	node* mid = slow->next;
	slow->next = NULL; 
	// mergesort the two parts
	node* left = MergeSort(head, how, which);
	node* right = MergeSort(mid, how, which);
	// merge
	return Merge(left, right, how, which);
}

/*--------------------help--------------------*/

