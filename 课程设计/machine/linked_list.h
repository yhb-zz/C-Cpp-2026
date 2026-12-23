#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdint.h>

struct Node {
    int x, y, pre_score;
    int16_t score;
    struct Node *next;
};

typedef struct Node Node;

Node *new_node(int x, int y, Node * last);

void free_linked_list(Node *head);

int score_find(Node * head, _Bool is_max);

int * pos_find(Node * head, _Bool is_max);

Node * sort_insert(Node *head, int x, int y, int pre_score);

#endif // LINKED_LIST_H
