#include <stdio.h>
#include <string.h>
#include "user_interface.h"

void print_text(const char *text){
    if(text != NULL){
        printf("%s", text);
    }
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
