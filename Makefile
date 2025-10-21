kana_tables_debug.o: kana_tables.c kana_tables.h
	gcc -g -Wall -c kana_tables.c -o kana_tables_debug.o

gokana_debug: gokana.c kana_tables_debug.o
	ctags *.c *.h
	gcc -g -Wall gokana.c kana_tables_debug.o -o gokana_debug

kana_tables.o: kana_tables.c kana_tables.h
	gcc -c kana_tables.c -o kana_tables.o

gokana: gokana.c kana_tables.o
	gcc gokana.c kana_tables.o -o gokana
