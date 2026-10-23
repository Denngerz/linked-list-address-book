CC = gcc
CFLAGS = -g -Wall -Wextra
CPPFLAGS = -Iinclude

SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,build/%.o,$(SRCS))
EX = bin/adress_book

.PHONY: all clean adress_book

all: $(EX)

adress_book: $(EX)

$(EX): $(OBJS)
	mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJS): build/%.o: src/%.c
	mkdir -p $(@D)
	$(CC) -c $(CFLAGS) $(CPPFLAGS) $< -o $@

clean:
	$(RM) $(EX) $(OBJS)