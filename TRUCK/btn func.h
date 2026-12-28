#pragma once
#ifndef CORE_H
#define CORE_H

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
void PrintGoodsInfo();
node* find(node* head, char id);
void insert(node* head, char dest, float m, float limit, category type);
void modify(node* head, char old_id, char new_id, float m, float limit, category type);
void del(node* head, char id);
node* Merge(node* a, node* b, order how, attribute which);
node* MergeSort(node* head, order how, attribute which);

#endif