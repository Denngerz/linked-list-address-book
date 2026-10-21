#include <stdlib.h>
#include <string.h>
#include "address_book.h"

int address_book_init(AddressBook *book, const char *file_path){
    return 0;
}

void address_book_show(const AddressBook *book){

}

uint8_t address_book_add(AddressBook *book, const Address *addr){
    return 0;
}

uint8_t address_book_add_at(AddressBook *book, const Address *addr, int pos){
    return 0;
}

uint8_t address_book_delete_at(AddressBook *book, int pos){
    return 0;
}

uint8_t address_book_clear(AddressBook *book){
    return 0;
}

Address *address_book_get_at(const AddressBook *book, int pos){
    return NULL;
}

Address *address_book_find_by_name(const AddressBook *book, const char *name){
    return NULL;
}

Address *address_book_find_by_surname(const AddressBook *book, const char *surname){
    return NULL;
}

Address *address_book_find_by_email(const AddressBook *book, const char *email){
    return NULL;
}

Address *address_book_find_by_phone(const AddressBook *book, const char *phone){
    return NULL;
}
