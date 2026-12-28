#include "raylib.h"
#include "raygui.h"
#include<stdio.h>
#include<stdlib.h>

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

/* print goods' information */
void PrintGoodsInfo() {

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

