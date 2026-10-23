CC = gcc
CFLAGS = -g -Wall -Wextra -fPIC
CPPFLAGS = -Iinclude

SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,build/%.o,$(SRCS))
LIB = liblinked_list.so

.PHONY: all clean

all: $(LIB)

$(LIB): $(OBJS)
	$(CC) -shared -o $(LIB) $(OBJS)

$(OBJS): build/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $< -o $@

clean:
	$(RM) $(OBJS) $(LIB)