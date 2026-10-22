#ifndef SINGLE_LINKED_LIST_H
#define SINGLE_LINKED_LIST_H

#include <stdint.h>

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
uint8_t append_node(SingleLinkedList *list, Node *new_node);
uint8_t insert_node(SingleLinkedList *list, Node *new_node, int pos);
uint8_t pop_node_at(SingleLinkedList *list, int pos);
uint8_t free_all_nodes(SingleLinkedList *list);
uint8_t free_node(SingleLinkedList *list, Node *node);

Node *get_node_at(const SingleLinkedList *list, int pos);

#endif