#include <stdio.h>
#include <stdlib.h>
#include "menu_handle.h"
#include "address_book.h"
#include "address_book_print.h"

uint8_t handle_choice(char* choice, AddressBook *book){
    if(choice == NULL){
        fprintf(stderr, "handle_choice: invalid parameters\n");
        return 1;
    }

    char *end;
    long selected = strtol(choice, &end, 10);

    if(end == choice || *end != '\0'){
        fprintf(stderr, "handle_choice: invalid choice value\n");
        return 1;
    }

    switch (selected)
    {
    case 1:
        return display_book_handle(book);
    case 2:
        return add_address_handle(book);
    case 3:
        return add_address_at_handle(book);
    case 4:
        return delete_address_at_handle(book);
    case 5:
        return clear_book_handle(book);
    case 6:
        return get_address_at_handle(book);
    case 7:
        return find_by_name_handle(book);
    case 8:
        return find_by_surname_handle(book);
    case 9:
        return find_by_email_handle(book);
    case 10:
        return find_by_phone_handle(book);

    default:
        fprintf(stderr, "handle_choice: unknown option %ld\n", selected);
        return 1;
    }
}

uint8_t display_book_handle(const AddressBook *book){
    return 0;
}

uint8_t add_address_handle(AddressBook *book){
    return 0;
}

uint8_t add_address_at_handle(AddressBook *book){
    return 0;
}

uint8_t delete_address_at_handle(AddressBook *book){
    return 0;
}

uint8_t clear_book_handle(AddressBook *book){
    return 0;
}

uint8_t get_address_at_handle(const AddressBook *book){
    return 0;
}

uint8_t find_by_name_handle(const AddressBook *book){
    return 0;
}

uint8_t find_by_surname_handle(const AddressBook *book){
    return 0;
}

uint8_t find_by_email_handle(const AddressBook *book){
    return 0;
}   

uint8_t find_by_phone_handle(const AddressBook *book){
    return 0;
}