#include "list_error.h"

const char *list_get_error_string(int error){
    switch (error)
    {
    case LIST_SUCCESS:
        return "success";
    case MEMORY_E:
        return "out of memory error";
    case BAD_FUNC_ARG:
        return "Bad function argument provided";

    default:
        return "unknown error";
    }
}
