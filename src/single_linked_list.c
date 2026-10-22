#include <stdlib.h>
#include <stdio.h>
#include "single_linked_list.h"

SingleLinkedList *create_single_linked_list(void){
    SingleLinkedList *list = malloc(sizeof(SingleLinkedList));
    if (list == NULL){
        perror("create_single_linked_list: malloc failed");
        return NULL;
    }
        
    list->head = NULL;
    list->size = 0;
    return list;
}

Node *create_node(void){
    Node *node = malloc(sizeof(Node));
    if (node == NULL){
        perror("create_node: malloc failed");
        return NULL;
    }
        
    node->next = NULL;
    node->data = NULL;
    return node;
}

uint8_t append_node(SingleLinkedList *list, Node *new_node){
    if(list == NULL || new_node == NULL){
        fprintf(stderr, "append_node: invalid parameters\n");
        return 1;
    }

    if(list->head == NULL){
        list->head = new_node;
    }
    else{
        Node *current = list->head;
        while (current->next != NULL){
            current = current->next;
        }
        current->next = new_node;
    }

    list->size += 1;
    return 0;
}

uint8_t insert_node(SingleLinkedList *list, Node *new_node, int pos){
    if(new_node == NULL || list == NULL){
        fprintf(stderr, "insert_node: invalid parameters\n");
        return 1;
    }
    if(pos > list->size || pos < 0){
        fprintf(stderr, "insert_node: invalid position\n");
        return 1;
    }

    Node *current = list->head;
    Node *previous = NULL;

    if(pos == list->size){
        return append_node(list, new_node);
    }

    int counter = 0;
    while (current != NULL) {
        if(counter != pos){
            previous = current;
            current = current->next;
        }
        else{
            if(previous != NULL){
                previous->next = new_node;
                new_node->next = current;
                list->size += 1;
                return 0;
            }
            else{
                new_node->next = current;
                list->head = new_node;
                list->size += 1;
                return 0;
            }
        }

        ++counter;
    }

    return 1;
}

uint8_t pop_node_at(SingleLinkedList *list, int pos){
    if(list == NULL){
        fprintf(stderr, "pop_node_at: invalid parameters\n");
        return 1;
    }
    if(pos >= list->size || pos < 0){
        fprintf(stderr, "pop_node_at: invalid position\n");
        return 1;
    }

    Node *current = list->head;

    for(int i = 0; i < pos; i++){
        current = current->next;
    }
    
    return free_node(list, current);
}

uint8_t free_all_nodes(SingleLinkedList *list){
    if(list == NULL){
        fprintf(stderr, "free_all_nodes: invalid parameters\n");
        return 1;
    }

    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    list->head = NULL;
    list->size = 0;

    return 0;
}

uint8_t free_node(SingleLinkedList *list, Node *node){
    if(list == NULL){
        fprintf(stderr, "free_node: invalid parameters\n");
        return 1;
    }
    
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL){
        if(current != node){
            previous = current;
            current = current->next;
        }
        else{
            if(previous == NULL){
                list->head = current->next;
            }
            else{
                previous->next = current->next;
            }
            free(current->data);
            free(current);
            list->size -= 1;
            return 0;
        }
    }
    return 1;
}

Node *get_node_at(const SingleLinkedList *list, int pos){
    if(list == NULL){
        fprintf(stderr, "get_node_at: invalid parameters\n");
        return NULL;
    }
    if(pos >= list->size || pos < 0){
        fprintf(stderr, "get_node_at: invalid position\n");
        return NULL;
    }

    Node *current = list->head;
    for(int i = 0; i < pos; i++){
        current = current->next;
    }

    return current;
}