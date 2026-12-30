#pragma once
#ifndef BRN_FUNC_H
#define BTN_FUNC_H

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
enum att{
	cate, limit, mass
};

typedef struct node {
	char id[MAX_INPUT_CHARS+1];
	float m;
	float limit;
	category cate;
	struct node* next;
}node;

extern int len;
extern float load;
extern float speed;

char* f_to_s(float value);
void BuildNodes(node* head, int times);

node* InitList();
node* get_1(node* head, int idx);
void insert(node* head, char* id, char* str_m, char* str_limit, category cate);
void modify(node* head, int idx, char* new_id, char* str_m, char* str_limit, category cate);
void del(node* head, int idx);
node* Merge(node* a, node* b, order how, attribute which);
node* MergeSort(node* head, order how, attribute which);

#endif