#include <stdlib.h>
#include "single_linked_list.h"

SingleLinkedList *create_single_linked_list(void){
    SingleLinkedList *list = malloc(sizeof(SingleLinkedList));
    if (list == NULL){
        return NULL;
    }
        
    list->head = NULL;
    list->size = 0;
    return list;
}

Node *create_node(void){
    Node *node = malloc(sizeof(Node));
    if (node == NULL){
        return NULL;
    }
        
    node->next = NULL;
    node->data = NULL;
    return node;
}

int append_node(SingleLinkedList *list, Node *new_node){
    if(list == NULL || new_node == NULL){
        return BAD_FUNC_ARG;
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
    return LIST_SUCCESS;
}

int insert_node(SingleLinkedList *list, Node *new_node, int pos){
    if(new_node == NULL || list == NULL){
        return BAD_FUNC_ARG;
    }
    if(pos > list->size || pos < 0){
        return BAD_FUNC_ARG;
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
                return LIST_SUCCESS;
            }
            else{
                new_node->next = current;
                list->head = new_node;
                list->size += 1;
                return LIST_SUCCESS;
            }
        }

        ++counter;
    }

    return BAD_FUNC_ARG;
}

int pop_node_at(SingleLinkedList *list, int pos){
    if(list == NULL){
        return BAD_FUNC_ARG;
    }
    if(pos >= list->size || pos < 0){
        return BAD_FUNC_ARG;
    }

    Node *current = list->head;

    for(int i = 0; i < pos; i++){
        current = current->next;
    }
    
    return free_node(list, current);
}

int free_all_nodes(SingleLinkedList *list){
    if(list == NULL){
        return BAD_FUNC_ARG;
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

    return LIST_SUCCESS;
}

int free_node(SingleLinkedList *list, Node *node){
    if(list == NULL || node == NULL){
        return BAD_FUNC_ARG;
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
            return LIST_SUCCESS;
        }
    }
    return BAD_FUNC_ARG;
}

Node *get_node_at(const SingleLinkedList *list, int pos){
    if(list == NULL){
        return NULL;
    }
    if(pos >= list->size || pos < 0){
        return NULL;
    }

    Node *current = list->head;
    for(int i = 0; i < pos; i++){
        current = current->next;
    }

    return current;
}