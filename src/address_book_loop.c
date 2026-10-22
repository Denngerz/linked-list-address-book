#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "address_book_loop.h"
#include "menu_handle.h"
#include "user_interface.h"
#include "address_book_print.h"

uint8_t run_loop(AddressBook *address_book, char* path){
    char buffer[1000];
    print_text("\n======= Hello! Please enter 1 if you want to load your address book or enter 0 to exit the application =======\n");

    char* user_choice = get_user_input(buffer, sizeof(buffer));
    if(user_choice == NULL){
        goto exit;
    }
    if(user_choice[0] == '0'){
        goto exit;
    }

    print_text("Initializing address book...\n");
    int init_status = address_book_init(address_book, path);
    if(init_status == 1){
        print_text("Unable to initialize address book\n");
    }
    else if(init_status == 2){
        print_text("addresses.csv not found, starting with an empty address book\n");
    }
    else{
        print_text("Successfully initialized address book\n");
    }

    print_text("Click any key to continue");
    get_user_input(buffer, sizeof(buffer));
    system("clear");

    while (1){
        print_menu();
        print_text("\n\n");

        user_choice = get_user_input(buffer, sizeof(buffer));
        if(user_choice == NULL){
            break;
        }
        
        if(handle_choice(user_choice, address_book) == 2){
            break;
        }

        print_text("Click any key to continue");
        get_user_input(buffer, sizeof(buffer));
        system("clear");
    }

exit:
    address_book_clear(address_book);
    address_book->list = NULL;

    print_text("\n======= Closing the application =======\n");

    return 0;
}