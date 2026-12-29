#pragma once
#ifndef CORE_H
#define CORE_H

#define MAX_INPUT_CHARS 16

#define MAXV 120
#define MINV 60
#define CAPACITY 1000

typedef int category;
enum cate {
	fargile, normal, precision
};

typedef int order;
enum ord {
	increasing, declining
};

typedef int attribute;
enum {
	cate, limit, mass
};

typedef struct node {

	char id[MAX_INPUT_CHARS+1];
	float m;
	float limit;
	category type;
	struct node* next;
}node;

extern int len;
extern float load;
extern float speed;

node* InitList();
node* find(node* head, char* id);
node* get(node* head, int idx);
void insert(node* head, char* id, char* C_m, char* C_limit, category cate);
void modify(node* head, char* old_id, char* new_id, char* C_m, char* C_limit, category cate);
void del(node* head, char* id);
node* Merge(node* a, node* b, order how, attribute which);
node* MergeSort(node* head, order how, attribute which);

char* FtoC(float f);
void BuildNodes(node* head, int times);

#endif