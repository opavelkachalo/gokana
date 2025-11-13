CC = gcc
CFLAGS = -g -Wall

kana_tables_debug.o: kana_tables.c kana_tables.h
	$(CC) $(CFLAGS) -c $< -o $@

gokana_debug: gokana.c kana_tables_debug.o
	ctags *.c *.h
	$(CC) $(CFLAGS) $^ -o $@

kana_tables.o: kana_tables.c kana_tables.h
	$(CC) -c $< -o $@

gokana: gokana.c kana_tables.o
	$(CC) $^ -o $@

run: gokana
	./gokana

clean:
	rm -f *.o gokana

install: gokana
	cp gokana /usr/local/bin/
