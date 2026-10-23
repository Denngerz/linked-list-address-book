#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <signal.h>
#include "address_book_loop.h"
#include "menu_handle.h"
#include "user_interface.h"
#include "address_book_print.h"

static volatile sig_atomic_t stop_requested = 0;

static void handle_stop_signal(int signo){
    (void)signo;
    stop_requested = 1;
}

uint8_t register_signal_handlers(void){
    struct sigaction sa = {0};
    sa.sa_handler = handle_stop_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    if(sigaction(SIGINT, &sa, NULL) == -1 || sigaction(SIGTERM, &sa, NULL) == -1 || sigaction(SIGQUIT, &sa, NULL) == -1){
        perror("register_signal_handlers: sigaction");
        return 1;
    }

    return 0;
}

uint8_t run_loop(AddressBook *address_book, char* path){    
    char buffer[1000];
    print_text("\n======= Hello! Please enter 1 if you want to load your address book or enter 0 to exit the application =======\n");

    char* user_choice = get_user_input(buffer, sizeof(buffer));
    if(user_choice == NULL || stop_requested){
        goto exit;
    }
    if(user_choice[0] == '0'){
        goto exit;
    }

    print_text("Initializing address book...\n");
    int init_status = address_book_init(address_book, path);
    if(init_status == 1 && address_book->list == NULL){
        print_text("Unable to initialize address book\n");
        goto exit;
    }
    else if(init_status == 1){
        print_text("Unable to load addresses.csv, starting with an empty address book\n");
    }
    else if(init_status == 2){
        print_text("addresses.csv not found, starting with an empty address book\n");
    }
    else{
        print_text("Successfully initialized address book\n");
    }

    print_text("Click any key to continue");
    get_user_input(buffer, sizeof(buffer));

    if(stop_requested){
        goto exit;
    } 

    system("clear");

    while (1){
        print_menu();
        print_text("\n\n");

        user_choice = get_user_input(buffer, sizeof(buffer));
        if(user_choice == NULL){
            break;
        }
        
        if(handle_choice(user_choice, address_book) == 2 || stop_requested){
            break;
        }

        print_text("Click any key to continue");
        get_user_input(buffer, sizeof(buffer));

        if(stop_requested){
            break;
        }

        system("clear");
    }

exit:
    address_book_clear(address_book);
    address_book->list = NULL;

    print_text("\n======= Closing the application =======\n");

    return 0;
}