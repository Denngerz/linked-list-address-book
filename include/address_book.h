#ifndef ADDRESS_BOOK_H
#define ADDRESS_BOOK_H

#include <stdint.h>
#include "single_linked_list.h"

#define ADDRESS_NAME_SIZE 64
#define ADDRESS_SURNAME_SIZE 64
#define ADDRESS_EMAIL_SIZE 256
#define ADDRESS_PHONE_SIZE 32

typedef struct Address {
    char name[ADDRESS_NAME_SIZE];
    char surname[ADDRESS_SURNAME_SIZE];
    char email[ADDRESS_EMAIL_SIZE];
    char phone_number[ADDRESS_PHONE_SIZE];
} Address;

typedef struct AddressBook {
    SingleLinkedList *list;
} AddressBook;

int address_book_init(AddressBook *book, const char *file_path);
void address_book_show(const AddressBook *book);
uint8_t address_book_add(AddressBook *book, const Address *addr);
uint8_t address_book_add_at(AddressBook *book, const Address *addr, int pos);
uint8_t address_book_delete_at(AddressBook *book, int pos);
uint8_t address_book_clear(AddressBook *book);

Address *address_book_get_at(const AddressBook *book, int pos);
Address *address_book_find_by_name(const AddressBook *book, const char *name);
Address *address_book_find_by_surname(const AddressBook *book, const char *surname);
Address *address_book_find_by_email(const AddressBook *book, const char *email);
Address *address_book_find_by_phone(const AddressBook *book, const char *phone);

Address *address_create_new(const char *new_name, const char *new_surname, const char *email, const char *phone_number);
void address_show(const Address *addr);

#endif