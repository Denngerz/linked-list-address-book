.PHONY: all src lib clean

all: src

src: lib
	$(MAKE) -C src

lib:
	$(MAKE) -C lib/linked_list

clean:
	$(MAKE) -C lib/linked_list clean
	$(MAKE) -C src clean