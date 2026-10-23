#ifndef LIST_ERROR_H
#define LIST_ERROR_H

/* Error codes follow wolfSSL/wolfCrypt values:
   https://www.wolfssl.com/documentation/manuals/wolfssl/appendix06.html */
enum ListError {
    LIST_SUCCESS = 0,
    MEMORY_E = -125,
    BAD_FUNC_ARG = -173
};

const char *list_get_error_string(int error);

#endif
