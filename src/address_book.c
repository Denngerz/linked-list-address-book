#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "address_book.h"

AddressBook *create_address_book(void){
    AddressBook *address_book = malloc(sizeof(AddressBook));
    if(address_book == NULL){
        perror("create_address_book: failed to create AddressBook");
        return NULL;
    }

    address_book->list = NULL;
    return address_book;
}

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

    if(address_book_clear(book) != 0){
        fprintf(stderr, "address_book_init: unable to clear book\n");
        return 1;
    }

    book->list = create_single_linked_list();

    if(book->list == NULL){
        fprintf(stderr, "address_book_init: unable to create list: %s\n", list_get_error_string(MEMORY_E));
        return 1;
    }

    FILE *fptr;
    fptr = fopen(file_path, "r");

    if(fptr == NULL){
        return 2;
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
    free_all_nodes(book->list);
    return 1;
}

uint8_t address_book_add(AddressBook *book, Address *addr){
    if(book == NULL || addr == NULL){
        fprintf(stderr, "address_book_add: invalid parameters\n");
        return 1;
    }

    Node *nodeptr = create_node();
    if(nodeptr == NULL){
        fprintf(stderr, "address_book_add: unable to create node: %s\n", list_get_error_string(MEMORY_E));
        return 1;
    }

    nodeptr->data = addr;
    int status = append_node(book->list, nodeptr);
    if(status != LIST_SUCCESS){
        fprintf(stderr, "address_book_add: %s\n", list_get_error_string(status));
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
        fprintf(stderr, "address_book_add_at: unable to create node: %s\n", list_get_error_string(MEMORY_E));
        return 1;
    }

    nodeptr->data = addr;
    int status = insert_node(book->list, nodeptr, pos);
    if(status != LIST_SUCCESS){
        fprintf(stderr, "address_book_add_at: %s\n", list_get_error_string(status));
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

    int status = pop_node_at(book->list, pos);
    if(status != LIST_SUCCESS){
        fprintf(stderr, "address_book_delete_at: %s\n", list_get_error_string(status));
        return 1;
    }

    return 0;
}

uint8_t address_book_clear(AddressBook *book){
    if(book == NULL){
        fprintf(stderr, "address_book_clear: invalid parameters\n");
        return 1;
    }

    if(book->list == NULL){
        return 0;
    }

    int status = free_all_nodes(book->list);
    if(status != LIST_SUCCESS){
        fprintf(stderr, "address_book_clear: %s\n", list_get_error_string(status));
        return 1;
    }

    free(book->list);
    book->list = NULL;
    return 0;
}

uint8_t address_book_remove_all(AddressBook *book){
    if(book == NULL || book->list == NULL){
        fprintf(stderr, "address_book_remove_all: invalid parameters\n");
        return 1;
    }

    int status = free_all_nodes(book->list);
    if(status != LIST_SUCCESS){
        fprintf(stderr, "address_book_remove_all: %s\n", list_get_error_string(status));
        return 1;
    }

    return 0;
}

Address *address_book_get_at(const AddressBook *book, int pos){
    if(book == NULL || pos < 0){
        fprintf(stderr, "address_book_get_at: invalid parameters\n");
        return NULL;
    }

    Node *nodeptr = get_node_at(book->list, pos);
    if(nodeptr == NULL){
        fprintf(stderr, "address_book_get_at: %s\n", list_get_error_string(BAD_FUNC_ARG));
        return NULL;
    }

    return nodeptr->data;
}

static const char *get_name(const Address *a){return a->name;}
static const char *get_surname(const Address *a){return a->surname;}
static const char *get_email(const Address *a){return a->email;}
static const char *get_phone(const Address *a){return a->phone_number;}

Address *find_by_field(const AddressBook *book, const char *value, 
                        const char *(*get_field)(const Address *), 
                        const char *caller, int start, int *pos){
    if(book == NULL || book -> list == NULL || value == NULL || start < 0){
        fprintf(stderr, "%s: invalid parameters\n", caller);
        return NULL;
    }

    Node *nodeptr = book->list->head;
    for(int i = 0; i < book->list->size; i++){
        Address* data = nodeptr->data;
        if(i >= start && strcmp(get_field(data), value) == 0){
            if(pos != NULL){
                *pos = i;
            }
            return data;
        }

        nodeptr = nodeptr->next;
    }

    return NULL;
}

Address *address_book_find_by_name(const AddressBook *book, const char *name, int start, int *pos){
    return find_by_field(book, name, get_name, __func__, start, pos);
}

Address *address_book_find_by_surname(const AddressBook *book, const char *surname, int start, int *pos){
    return find_by_field(book, surname, get_surname, __func__, start, pos);
}

Address *address_book_find_by_email(const AddressBook *book, const char *email, int start, int *pos){
    return find_by_field(book, email, get_email, __func__, start, pos);
}

Address *address_book_find_by_phone(const AddressBook *book, const char *phone, int start, int *pos){
    return find_by_field(book, phone, get_phone, __func__, start, pos);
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