CC = gcc
CFLAGS = -g -Wall -Wextra
CPPFLAGS = -I../include -I../lib/linked_list/include
LDFLAGS = -L../lib/linked_list -Wl,-rpath,'$$ORIGIN/../lib/linked_list'
LDLIBS = -llinked_list

SRCS = $(wildcard *.c)
OBJS = $(patsubst %.c,../build/%.o,$(SRCS))
EX = ../bin/address_book

.PHONY: all clean address_book

all: address_book

address_book: $(EX)

$(EX): $(OBJS)
	mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJS): ../build/%.o: %.c
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $< -o $@

clean:
	$(RM) $(EX) $(OBJS)