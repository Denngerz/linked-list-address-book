#include <stdio.h>
#include <stdlib.h>
#include "menu_handle.h"
#include "address_book.h"
#include "address_book_print.h"
#include "user_interface.h"

void print_menu(void){
        print_text("Choose action:");
        print_text("\n0. Exit application");
        print_text("\n1. Display all records in address book  \n2. Add new address to the book \n3. Add new address at position");
        print_text("\n4. Delete address at position \n5. Clear whole address book \n6. Get address by pos");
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
    case 0:
        return 2;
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

static char *read_name(char *buffer, int size){
    if(read_field("Enter name: ", buffer, size) != 0){
        return NULL;
    }

    return buffer;
}

static char *read_surname(char *buffer, int size){
    if(read_field("Enter surname: ", buffer, size) != 0){
        return NULL;
    }

    return buffer;
}

static char *read_email(char *buffer, int size){
    if(read_field("Enter email: ", buffer, size) != 0){
        return NULL;
    }

    return buffer;
}

static char *read_phone_number(char *buffer, int size){
    if(read_field("Enter phone number: ", buffer, size) != 0){
        return NULL;
    }

    return buffer;
}

static Address *read_address(void){
    char name[ADDRESS_NAME_SIZE];
    char surname[ADDRESS_SURNAME_SIZE];
    char email[ADDRESS_EMAIL_SIZE];
    char phone_number[ADDRESS_PHONE_SIZE];

    if(read_name(name, sizeof(name)) == NULL ||
       read_surname(surname, sizeof(surname)) == NULL ||
       read_email(email, sizeof(email)) == NULL ||
       read_phone_number(phone_number, sizeof(phone_number)) == NULL){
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

    if(selected < 1 || selected > max_position){
        fprintf(stderr, "read_position: position out of range (1-%d)\n", max_position);
        return -1;
    }

    return (int)selected;
}

uint8_t display_book_handle(const AddressBook *book){
    address_book_print(book);
    return 0;
}

uint8_t add_address_handle(AddressBook *book){
    Address *address = read_address();
    if(address == NULL){
        return 1;
    }

    if(address_book_add(book, address) != 0){
        free(address);
        return 1;
    }

    return 0;
}

uint8_t add_address_at_handle(AddressBook *book){   
    Address *address = read_address();
    int pos = read_position(book->list->size + 1);
    if(pos == -1){
        free(address);
        return 1;
    }

    if(address_book_add_at(book, address, pos - 1) != 0){
        free(address);
        return 1;
    }

    return 0;
}

uint8_t delete_address_at_handle(AddressBook *book){
    int pos = read_position(book->list->size);
    if(pos == -1){
        return 1;
    }

    return address_book_delete_at(book, pos - 1);
}

uint8_t clear_book_handle(AddressBook *book){
    return address_book_remove_all(book);
}

uint8_t get_address_at_handle(const AddressBook *book){
    int pos = read_position(book->list->size);

    if(pos == -1){
        return 1;
    }

    Address *address = address_book_get_at(book, pos - 1);
    if(address == NULL){
        return 1;
    }
    address_print(address, pos);

    return 0;
}

uint8_t find_by_name_handle(const AddressBook *book){
    char buffer[ADDRESS_NAME_SIZE];
    int pos = 0;

    char *name = read_name(buffer, sizeof(buffer));
    if(name == NULL){
        fprintf(stderr, "find_by_name_handle: invalid name\n");
        return 1;
    }

    int found = 0;
    Address *address = address_book_find_by_name(book, name, 0, &pos);
    while(address != NULL){
        address_print(address, pos + 1);
        found++;
        address = address_book_find_by_name(book, name, pos + 1, &pos);
    }

    if(found == 0){
        fprintf(stderr, "find_by_name_handle: unable to find address\n");
        return 1;
    }

    return 0;
}

uint8_t find_by_surname_handle(const AddressBook *book){
    char buffer[ADDRESS_SURNAME_SIZE];
    int pos = 0;

    char *surname = read_surname(buffer, sizeof(buffer));
    if(surname == NULL){
        fprintf(stderr, "find_by_surname_handle: invalid surname\n");
        return 1;
    }

    int found = 0;
    Address *address = address_book_find_by_surname(book, surname, 0, &pos);
    while(address != NULL){
        address_print(address, pos + 1);
        found++;
        address = address_book_find_by_surname(book, surname, pos + 1, &pos);
    }

    if(found == 0){
        fprintf(stderr, "find_by_surname_handle: unable to find address\n");
        return 1;
    }

    return 0;
}

uint8_t find_by_email_handle(const AddressBook *book){
    char buffer[ADDRESS_EMAIL_SIZE];
    int pos = 0;

    char *email = read_email(buffer, sizeof(buffer));
    if(email == NULL){
        fprintf(stderr, "find_by_email_handle: invalid email\n");
        return 1;
    }

    int found = 0;
    Address *address = address_book_find_by_email(book, email, 0, &pos);
    while(address != NULL){
        address_print(address, pos + 1);
        found++;
        address = address_book_find_by_email(book, email, pos + 1, &pos);
    }

    if(found == 0){
        fprintf(stderr, "find_by_email_handle: unable to find address\n");
        return 1;
    }

    return 0;
}   

uint8_t find_by_phone_handle(const AddressBook *book){
    char buffer[ADDRESS_PHONE_SIZE];
    int pos = 0;

    char *phone_number = read_phone_number(buffer, sizeof(buffer));
    if(phone_number == NULL){
        fprintf(stderr, "find_by_phone_handle: invalid phone number\n");
        return 1;
    }

    int found = 0;
    Address *address = address_book_find_by_phone(book, phone_number, 0, &pos);
    while(address != NULL){
        address_print(address, pos + 1);
        found++;
        address = address_book_find_by_phone(book, phone_number, pos + 1, &pos);
    }

    if(found == 0){
        fprintf(stderr, "find_by_phone_handle: unable to find address\n");
        return 1;
    }

    return 0;
}