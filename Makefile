CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -g
GTK = $(shell pkg-config --cflags --libs gtk+-2.0)
# Glade's generated files predate these warnings.
GLADE_FLAGS = -Wno-unused-parameter -Wno-deprecated-declarations -Wno-unused-but-set-variable
DEFS = -DPACKAGE_LOCALE_DIR='""' -DPACKAGE_DATA_DIR='"/usr/share"' -DGETTEXT_PACKAGE='"votes"' -DPACKAGE='"votes"'

votes: src/*.c src/*.h
	$(CC) $(CFLAGS) $(GLADE_FLAGS) $(DEFS) -o $@ src/*.c $(GTK) -export-dynamic

test: tests/test_store.c src/bureau_store.c src/bureau_store.h
	$(CC) $(CFLAGS) -Isrc -o test_store tests/test_store.c src/bureau_store.c
	./test_store

run: votes
	./votes

clean:
	rm -f votes test_store

.PHONY: test run clean
