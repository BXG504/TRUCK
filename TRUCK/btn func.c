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
enum cate {
	fargile,normal,precision
};

typedef int order;
enum ord {
	increasing,declining
};

typedef int attribute;
enum {
	cate,limit,mass
};

typedef struct node{
	char id[MAX_INPUT_CHARS + 1];
	float m;
	float limit;
	category cate;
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

/* find

return the prev node before the target node,
and correct the speed at the same time. */
node* find(node* head, char* id) {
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

/* get */
node* get(node* head, int idx) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	node* curr = head->next;
	for (int i = 1; head && i < idx; i++) curr = curr->next;
	return curr;
}

/* insert

insert after headnode */
void insert(node* head,char* id,char* C_m,char* C_limit,category cate) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	float F_m = CtoF(C_m);
	float F_limit = CtoF(C_limit);

	load += F_m;
	speed = min(speed, F_limit);
	len++;

	node* new = (node*)malloc(sizeof(node));
	strcpy_s(new->id, (unsigned)sizeof(new->id), id);
	new->m = F_m;
	new->limit = F_limit;
	new->cate = cate;
	new->next = head->next;
	head->next = new;
}

/* modify */
void modify(node* head, char* old_id, char* new_id, char* C_m, char* C_limit, category cate) {
	if (!head) { printf("ERROR : invalid headnode\n"); return; }
	float F_m = CtoF(C_m);
	float F_limit = CtoF(C_limit);

	node* prev = find(head, old_id);
	if (!prev)return;
	
	speed = min(speed, F_limit);
	load = load - prev->next->m + F_m;

	strcpy_s(prev->next->id, (unsigned)sizeof(prev->next->id), new_id);
	prev->next->m = F_m;
	prev->next->limit = F_limit;
	prev->next->cate = cate;
}

/* delete */
void del(node* head, char* id) {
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
	// by class
	if (which == cate) { 
		if (how == increasing) {
			if (a->cate <= b->cate) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == declining) {
			if (a->cate >= b->cate) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
	}
	// by limit
	if (which == limit) { 
		if (how == increasing) {
			if (a->limit <= b->limit) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == declining) {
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
	// by mass
	if (which == mass) { 
		if (how == increasing) {
			if (a->m <= b->m) {
				a->next = Merge(a->next, b, how, which);
				return a;
			}
			else {
				b->next = Merge(a, b->next, how, which);
				return b;
			}
		}
		else if (how == declining) {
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
float CtoF(char* buf){
	float f;
	memcpy(&f, buf, sizeof(float));
	return f;
}
char* FtoC(float f) {
	char buf[MAX_INPUT_CHARS + 1];
	snprintf(buf, sizeof(buf), "%.2f", f);
	return buf;
}

void BuildNodes(node* head,int times) { // use to debug
	node* curr = head;
	for (int i = 0;i < times;i++) {
		node* new = (node*)malloc(sizeof(node));
		strcpy_s(new->id,(unsigned)sizeof(new->id), "paper");
		new->m = 15.00;
		new->limit = 100.00;
		new->cate = normal;
		new->next = NULL;
		curr->next = new;
		curr = new;
		len++;
		speed = 100.00;
		load += 15.00;
	}
}
	