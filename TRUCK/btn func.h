#pragma once
#ifndef CORE_H
#define CORE_H

#define MAXV 120
#define MINV 60
#define CAPACITY 1000

typedef int category;
#define FRAGILE -1
#define NORMAL 0
#define PRECISION 1

typedef char* string;

typedef struct node {
	string id;
	float m;
	float limit;
	category type;
	struct node* next;
}node;

extern int len;
extern float load;
extern float speed;

node* InitList();
void PrintTruckStatus();
void PrintGoodsInfo();

#endif