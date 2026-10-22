#ifndef MENU_HANDLE_H
#define MENU_HANDLE_H

#include <stdint.h>
#include "address_book.h"

void print_menu(void);

uint8_t handle_choice(char* choice, AddressBook *book);

uint8_t display_book_handle(const AddressBook *book);
uint8_t add_address_handle(AddressBook *book);
uint8_t add_address_at_handle(AddressBook *book);
uint8_t delete_address_at_handle(AddressBook *book);
uint8_t clear_book_handle(AddressBook *book);
uint8_t get_address_at_handle(const AddressBook *book);
uint8_t find_by_name_handle(const AddressBook *book);
uint8_t find_by_surname_handle(const AddressBook *book);
uint8_t find_by_email_handle(const AddressBook *book);
uint8_t find_by_phone_handle(const AddressBook *book);

#endif