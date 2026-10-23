# Linked list address book

A console address book written in C. Contacts are loaded from a CSV file into a singly linked list and can be viewed, added, deleted and searched through a text menu.

## Features

- Load contacts from `~/addresses.csv`
- Display all contacts
- Add a contact to the end or at a given position
- Delete a contact at a given position
- Get a contact by position
- Find a contact by name, surname, email or phone number
- Clear the whole address book
- Exit cleanly, freeing all memory, on `Ctrl+C` (`SIGINT`), `SIGTERM` or `SIGQUIT`

## Requirements

- GCC or Clang with the default GNU C standard (the code uses POSIX `sigaction`, so a strict `-std=c99` build is not supported)
- Linux or macOS terminal

## Build

```
gcc -Wall -Wextra -Iinclude src/*.c -o address_book
```

## Usage

The application reads contacts from `addresses.csv` in your home directory. Copy the template from the project root to get started:

```
cp addresses.csv ~/addresses.csv
```

If the file is missing, or loading it fails, the application starts with an empty address book.

Each line is one contact, with no header line:

```
name,surname,email,phone_number
```

Run the application:

```
./address_book
```

Enter `1` to load the address book or `0` to exit. Then choose an action from the menu:

```
0. Exit application
1. Display all records in address book
2. Add new address to the book
3. Add new address at position
4. Delete address at position
5. Clear whole address book
6. Get address by pos
7. Find address by name
8. Find address by surname
9. Find address by email
10. Find address by phone number
```

Positions start from `1`.

## Project structure

| File | Description |
|---|---|
| `src/main.c` | Entry point: builds the CSV path, creates the address book and runs the application |
| `src/address_book_loop.c` | Application loop: greeting, loading the book and the menu loop |
| `src/menu_handle.c` | Menu choice handling and a handler for every menu option |
| `src/user_interface.c` | Printing text and reading user input |
| `src/address_book.c` | Address book API: loading, adding, deleting, searching |
| `src/address_book_print.c` | Printing addresses and the whole book |
| `src/single_linked_list.c` | Singly linked list implementation |
| `src/list_error.c` | Linked list error codes (based on wolfSSL error codes) and their messages |
| `include/` | Header files for all modules |
| `addresses.csv` | Template address book file |
