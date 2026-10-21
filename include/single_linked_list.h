#ifndef SINGLE_LINKED_LIST_H
#define SINGLE_LINKED_LIST_H

typedef struct Node {
    void *data;
    struct Node *next;
} Node;

typedef struct SingleLinkedList{
    Node *head;
    int size;
} SingleLinkedList;

#endif