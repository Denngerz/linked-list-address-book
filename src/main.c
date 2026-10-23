#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include "address_book.h"
#include "address_book_loop.h"

static char *build_address_book_path(char *buffer, size_t size){
    const char *home = getenv("HOME");
    if(home == NULL){
        fprintf(stderr, "build_address_book_path: HOME is not set\n");
        return NULL;
    }
    snprintf(buffer, size, "%s/addresses.csv", home);

    return buffer;
}

int main(void){
    if(register_signal_handlers() != 0){
        return 1;
    }

    char buffer[512];
    char* path = build_address_book_path(buffer, sizeof(buffer));
    if(path == NULL){
        return 1;
    }

    AddressBook *address_book = create_address_book();

    if(address_book == NULL){
        fprintf(stderr, "main: unable to create address_book\n");
        return 1;
    }
   
    uint8_t status = run_loop(address_book, path);

    free(address_book);
    address_book = NULL;

    return status;
}