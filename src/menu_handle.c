#include <stdio.h>
#include <stdlib.h>
#include "menu_handle.h"
#include "address_book.h"
#include "address_book_print.h"
#include "user_interface.h"

void print_menu(void){
        print_text("Choose action:");
        print_text("\n1. Display all records in address book  \n2. Add new address to the book \n3. Add new address at position");
        print_text("\n4. Delete address at position \n5. Clear whole asset book \n6. Get address by pos");
        print_text("\n7. Find address by name \n8. Find address by surname \n9. Find address by email \n10. Find address by phone number");
}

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

static uint8_t read_field(const char *prompt, char *buffer, int size){
    print_text(prompt);

    if(get_user_input(buffer, size) == NULL){
        fprintf(stderr, "read_field: unable to read input\n");
        return 1;
    }

    return 0;
}

static Address *read_address(void){
    char name[ADDRESS_NAME_SIZE];
    char surname[ADDRESS_SURNAME_SIZE];
    char email[ADDRESS_EMAIL_SIZE];
    char phone_number[ADDRESS_PHONE_SIZE];

    if(read_field("Enter name: ", name, sizeof(name)) != 0 ||
       read_field("Enter surname: ", surname, sizeof(surname)) != 0 ||
       read_field("Enter email: ", email, sizeof(email)) != 0 ||
       read_field("Enter phone number: ", phone_number, sizeof(phone_number)) != 0){
        return NULL;
    }

    return address_create_new(name, surname, email, phone_number);
}

static int read_position(int max_position){
    char position[16];

    if(read_field("Enter position: ", position, sizeof(position)) != 0){
        return -1;
    }

    char *end;
    long selected = strtol(position, &end, 10);
    if(end == position || *end != '\0'){
        fprintf(stderr, "read_position: invalid position\n");
        return -1;
    }

    if(selected < 0 || selected > max_position){
        fprintf(stderr, "read_position: position out of range (0-%d)\n", max_position);
        return -1;
    }

    return (int)selected;
}

uint8_t display_book_handle(const AddressBook *book){
    address_book_print(book);
    return 0;
}

uint8_t add_address_handle(AddressBook *book){
    return address_book_add(book, read_address());
}

uint8_t add_address_at_handle(AddressBook *book){   
    Address *address = read_address();
    int pos = read_position(book->list->size);
    if(address_book_add_at(book, address, pos) != 0){
        free(address);
        return 1;
    }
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