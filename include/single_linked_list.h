#ifndef SINGLE_LINKED_LIST_H
#define SINGLE_LINKED_LIST_H

#include <stdint.h>
#include "list_error.h"

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

typedef struct SingleLinkedList{
    Node *head;
    int size;
} SingleLinkedList;

SingleLinkedList *create_single_linked_list(void);
Node *create_node(void);
int append_node(SingleLinkedList *list, Node *new_node);
int insert_node(SingleLinkedList *list, Node *new_node, int pos);
int pop_node_at(SingleLinkedList *list, int pos);
int free_all_nodes(SingleLinkedList *list);
int free_node(SingleLinkedList *list, Node *node);

Node *get_node_at(const SingleLinkedList *list, int pos);

#endif