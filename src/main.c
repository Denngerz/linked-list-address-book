#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "address_book.h"
#include "address_book_print.h"

int main(){
    uint8_t status_code = 0;

    char path[512];
    const char *home = getenv("HOME");
    if(home == NULL){
        fprintf(stderr, "HOME is not set\n");
        return 1;
    }
    snprintf(path, sizeof(path), "%s/address_book.csv", home);

    AddressBook *address_book = create_address_book();

    if(address_book == NULL){
        fprintf(stderr, "main: unable to create address_book\n");
        return 1;
    }
   
    while (status_code == 0)
    {
        char buffer[1000];
        printf("Hello! Please enter 0 if you want to load your address book or enter 1 to exit the application\n");
        fgets (buffer, sizeof(buffer), stdin);

        if(buffer[0] =='1'){
            printf("Exiting the application...\n");
            status_code = 1;
            continue;
        }

        printf("Initializing address book...\n");
        if(address_book_init(address_book, path) == 1){
            printf("Unable to initialize address book\n");
            continue;
        }

        printf("Successfully initialized address book\n");
        address_book_show(address_book);
        fgets (buffer, sizeof(buffer), stdin);
    }

    if(address_book_clear(address_book) != 0){
        status_code = 2;
    }

    free(address_book);
    address_book = NULL;

    return status_code == 2 ? 1 : 0;
}