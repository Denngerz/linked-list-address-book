#include <stdio.h>
#include <string.h>
#include "user_interface.h"

void print_greeting(void){
    printf("Hello! Please enter 0 if you want to load your address book or enter 1 to exit the application\n");
}

void print_menu(void){
        printf("Choose action:");
        printf("\n1. Display all records in address book  \n2. Add new address to the book \n3. Add new address at position");
        printf("\n4. Delete address at position \n5. Clear whole asset book \n6. Get address by pos");
        printf("\n7. Find address by name \n8. Find address by surname \n9. Find address by email \n10. Find address by phone number");
}

char *get_user_input(char *buffer, int size){
    if(fgets(buffer, size, stdin) == NULL){
        return NULL;
    }

    size_t len = strcspn(buffer, "\n");
    if(buffer[len] == '\n'){
        buffer[len] = '\0';
    }
    else{
        int c;
        while((c = getchar()) != '\n' && c != EOF){}
    }

    return buffer;
}
