#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<errno.h>
#include<string.h>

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
enum att {
	mass,limit,cate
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
float speed = MAXV;

/*--------------------help--------------------*/
float s_to_f(char* str) {
	char* endptr = NULL;
	errno = 0;
	float value = strtof(str, &endptr);

	if (endptr == str) { printf("empty str when s_to_f\n"); return -1; }
	if (errno == ERANGE) { printf("invliad data when s_to_f\n"); return -1; }
	if (*endptr != '\0') { printf("invalid str when s_to_f\n"); return -1; }
	return value;
}

char* f_to_s(float value) {
	char str[MAX_INPUT_CHARS + 1];
	snprintf(str, sizeof(str), "%.2f", value);
	return str;
}

void BuildNodes(node* head, int times) { // use to debug
	node* curr = head;
	for (int i = 0;i < times;i++) {
		node* new = (node*)malloc(sizeof(node));
		strcpy_s(new->id, (unsigned)sizeof(new->id), "untitled");
		new->m = 0.00;
		new->limit = 120.00;
		new->cate = normal;
		new->next = NULL;
		curr->next = new;
		curr = new;

		len++;
		speed = min(speed,new->limit);
		load += new->m;
	}
}

/*--------------------list--------------------*/

/* init list

the headnode is dummy,which does not store datas. */
node* InitList() {
	node* headnode = (node*)malloc(sizeof(node));
	if (!headnode) { printf("WARNING : Failed to initialize\n");return NULL; }
	headnode->next = NULL;
	printf("initialize successfully\n");
	return headnode;
}

/* isexist */
bool isexist(node* head, char* id) {
	if (!head) { printf("ERROR : invalid headnode when isexist\n"); return; }
	node* curr = head->next;
	bool isfind = false;
	while (curr && !isfind) {
		if (strcmp(curr->id, id) == 0) isfind = true;
		curr = curr->next;
	}
	return isfind;
}

/* get_1

return the target node */
node* get_1(node* head, int idx) {
	if (!head) { printf("ERROR : invalid headnode when get_1\n"); return; }
	node* curr = head->next;
	for (int i = 1; curr && i < idx; i++) curr = curr->next;
	return curr;
}

/* get_2

return the prev node before the target node,
and correct the speed at the same time. */
node* get_2(node* head, int idx) {
	if (!head) { printf("ERROR : invalid headnode when get_2\n"); return; }
	node* prev = head;
	node* curr = head->next;
	int i = 1;
	bool isfind = false;
	speed = MAXV;
	for (curr;curr;curr = curr->next,i++) {
		if (i == idx)isfind = true;
		if (i != idx)speed = min(speed, curr->limit);
		if (!isfind)prev = prev->next;
	}
	if (!isfind) { printf("nonexistence when get_2,idx = %d\n",idx);return NULL; }
	return prev;
}

/* insert

insert after headnode */
void insert(node* head,char* id,char* str_m,char* str_limit,category cate) {
	if (!head) { printf("ERROR : invalid headnode when insert\n"); return; }
	if (isexist(head, id)) { printf("id already exists when insert\n");return; }

	float f_m = s_to_f(str_m);
	if (f_m == -1)return;
	float f_limit = s_to_f(str_limit);
	if (f_limit == -1)return;

	load += f_m;
	speed = min(speed, f_limit);
	len++;

	node* new = (node*)malloc(sizeof(node));
	strcpy_s(new->id, (unsigned)sizeof(new->id), id);
	new->m = f_m;
	new->limit = f_limit;
	new->cate = cate;
	new->next = head->next;
	head->next = new;
	printf("insert successfully\n");
}

/* modify */
void modify(node* head, int idx, char* new_id, char* str_m, char* str_limit, category cate) {
	if (!head) { printf("ERROR : invalid headnode when modify\n"); return; }

	float f_m = s_to_f(str_m);
	if (f_m == -1)return;
	float f_limit = s_to_f(str_limit);
	if (f_limit == -1)return;

	node* prev = get_2(head, idx);
	if (!prev)return;
	
	speed = min(speed, f_limit);
	load = load - prev->next->m + f_m;

	strcpy_s(prev->next->id, (unsigned)sizeof(prev->next->id), new_id);
	prev->next->m = f_m;
	prev->next->limit = f_limit;
	prev->next->cate = cate;
	printf("modify successfully\n");
}

/* delete */
void del(node* head, int idx) {
	if (!head) { printf("ERROR : invalid headnode when delete\n"); return; }
	
	node* prev = get_2(head, idx);
	if (!prev)return;
	
	load -= prev->next->m;
	len--;

	node* target = prev->next;
	prev->next = target->next;
	free(target);
	printf("delete successfully\n");
}

/* clear */
void clear(node* head) {
	if (!head) { printf("ERROR : invalid headnode when delete\n"); return; }
	node* curr = head->next;
	while (curr) {

	}
}

/* sort 

mergesort,opt order and attribute */
node* Merge(node* a, node* b, order how, attribute which) {
	if (!a) return b;
	if (!b) return a;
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
}

node* MergeSort(node* head, order how, attribute which) {
	if (!head) return NULL;
	if (!head->next) return head;
	// find the mid with two index
	node* slow = head;
	node* fast = head->next;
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