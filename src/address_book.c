#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "address_book.h"

static int parse_line(char *line, Address *out){
    line[strcspn(line, "\r\n")] = '\0';

    char *name = strtok(line, ",");
    char *surname = strtok(NULL, ",");
    char *email = strtok(NULL, ",");
    char *phone_number = strtok(NULL, ",");
    if(name == NULL || surname == NULL || email == NULL || phone_number == NULL){
        return 1;
    }

    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->surname, sizeof(out->surname), "%s", surname);
    snprintf(out->email, sizeof(out->email), "%s", email);
    snprintf(out->phone_number, sizeof(out->phone_number), "%s", phone_number);
    return 0;
}

int address_book_init(AddressBook *book, const char *file_path){
    if(book == NULL || file_path == NULL){
        fprintf(stderr, "address_book_init: invalid parameters\n");
        return 1;
    }

    book->list = create_single_linked_list();

    if(book->list == NULL){
        return 1;
    }

    FILE *fptr;
    fptr = fopen(file_path, "r");

    if(fptr == NULL){
        perror("address_book_init: failed to open file");
        address_book_clear(book);
        return 1;
    }

    char line[1000];
    while(fgets(line, sizeof(line), fptr)){
        Address parsed;
        if(parse_line(line, &parsed) != 0){
            continue;
        }

        Address *addr = address_create_new(parsed.name, parsed.surname, parsed.email, parsed.phone_number);
        if(addr == NULL){
            goto fail;
        }

        if(address_book_add(book, addr) != 0){
            free(addr);
            goto fail;
        }
    }

    fclose(fptr);
    return 0;

fail:
    fclose(fptr);
    address_book_clear(book);
    return 1;
}

void address_book_show(const AddressBook *book){
    if(book == NULL || book->list == NULL){
        fprintf(stderr, "address_book_show: invalid parameters\n");
        return;
    }

    Node *current = book->list->head;

    printf("===== Address Book ======\n");
    while(current != NULL){
        address_show(current->data);
        current = current->next;
    }
}

uint8_t address_book_add(AddressBook *book, Address *addr){
    if(book == NULL || addr == NULL){
        fprintf(stderr, "address_book_add: invalid parameters\n");
        return 1;
    }

    Node *nodeptr = create_node();
    if(nodeptr == NULL){
        return 1;
    }

    nodeptr->data = addr;
    if(append_node(book->list, nodeptr) != 0){
        free(nodeptr);
        return 1;
    }

    return 0;
}

uint8_t address_book_add_at(AddressBook *book, Address *addr, int pos){
    if(book == NULL || addr == NULL || pos < 0){
        fprintf(stderr, "address_book_add_at: invalid parameters\n");
        return 1;
    }

    Node *nodeptr = create_node();
    if(nodeptr == NULL){
        return 1;
    }

    nodeptr->data = addr;
    if(insert_node(book->list, nodeptr, pos) != 0){
        free(nodeptr);
        return 1;
    }

    return 0;
}

uint8_t address_book_delete_at(AddressBook *book, int pos){
    if(book == NULL || pos < 0){
        fprintf(stderr, "address_book_delete_at: invalid parameters\n");
        return 1;
    }

    if(pop_node_at(book->list, pos) != 0){
        return 1;
    }

    return 0;
}

uint8_t address_book_clear(AddressBook *book){
    if(book == NULL){
        fprintf(stderr, "address_book_clear: invalid parameters\n");
        return 1;
    }

    if(free_all_nodes(book->list) != 0){
        return 1;
    }

    free(book->list);
    book->list = NULL;
    return 0;
}

Address *address_book_get_at(const AddressBook *book, int pos){
    if(book == NULL || pos < 0){
        fprintf(stderr, "address_book_get_at: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = get_node_at(book->list, pos);
    if(nodeptr != NULL){
        return nodeptr->data;
    }

    return NULL;
}

Address *address_book_find_by_name(const AddressBook *book, const char *name){
    if (book == NULL || name == NULL){
        fprintf(stderr, "address_book_find_by_name: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = book->list->head;
    for(int i = 0; i < book->list->size; i++){
        Address* data = nodeptr->data;
        if(strcmp(data->name, name) == 0){
            return data;
        }

        nodeptr = nodeptr->next;
    }

    return NULL;
}

Address *address_book_find_by_surname(const AddressBook *book, const char *surname){
    if (book == NULL || surname == NULL){
        fprintf(stderr, "address_book_find_by_name: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = book->list->head;
    for(int i = 0; i < book->list->size; i++){
        Address* data = nodeptr->data;
        if(strcmp(data->surname, surname) == 0){
            return data;
        }

        nodeptr = nodeptr->next;
    }
    return NULL;
}

Address *address_book_find_by_email(const AddressBook *book, const char *email){
    if (book == NULL || email == NULL){
        fprintf(stderr, "address_book_find_by_name: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = book->list->head;
    for(int i = 0; i < book->list->size; i++){
        Address* data = nodeptr->data;
        if(strcmp(data->email, email) == 0){
            return data;
        }

        nodeptr = nodeptr->next;
    }
    return NULL;
}

Address *address_book_find_by_phone(const AddressBook *book, const char *phone){
    if (book == NULL || phone == NULL){
        fprintf(stderr, "address_book_find_by_name: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = book->list->head;
    for(int i = 0; i < book->list->size; i++){
        Address* data = nodeptr->data;
        if(strcmp(data->phone_number, phone) == 0){
            return data;
        }

        nodeptr = nodeptr->next;
    }
    return NULL;
}

Address *address_create_new(const char *new_name, const char *new_surname, const char *email, const char *phone_number){
    Address *addrprt = malloc(sizeof(Address));
    if(addrprt == NULL){
        perror("address_create_new: malloc failed");
        return NULL;
    }

    snprintf(addrprt->name, sizeof(addrprt->name), "%s", new_name);
    snprintf(addrprt->surname, sizeof(addrprt->surname), "%s", new_surname);
    snprintf(addrprt->email, sizeof(addrprt->email), "%s", email);
    snprintf(addrprt->phone_number, sizeof(addrprt->phone_number), "%s", phone_number);

    return addrprt;
}

void address_show(const Address *addr){
    if(addr == NULL){
        fprintf(stderr, "address_show: invalid parameters\n");
        return;
    }
    printf("%s, %s, %s, %s\n", addr->name, addr->surname, addr->email, addr->phone_number);
    printf("\n");
}