#include <stdlib.h>
#include <stdio.h>
#include "address_book_print.h"

void address_book_show(const AddressBook *book){
    if(book == NULL || book->list == NULL){
        fprintf(stderr, "address_book_show: invalid parameters\n");
        return;
    }

    Node *current = book->list->head;

    printf("===== Address Book ======\n");
    for(int i = 0; i < book->list->size; i++){
        address_show(current->data, i);
        current = current->next;
    }
}

void address_show(const Address *addr, const int pos){
    if(addr == NULL){
        fprintf(stderr, "address_show: invalid parameters\n");
        return;
    }
    printf("%d: %s, %s, %s, %s\n", pos, addr->name, addr->surname, addr->email, addr->phone_number);
    printf("\n");
}