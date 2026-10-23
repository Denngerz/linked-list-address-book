#ifndef ADDRESS_BOOK_LOOP_H
#define ADDRESS_BOOK_LOOP_H

#include <stdint.h>
#include "address_book.h"

uint8_t register_signal_handlers(void);

uint8_t run_loop(AddressBook *book, char* path);

#endif