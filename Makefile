kana_tables.o:
	gcc -g -Wall -c kana_tables.c -o kana_tables.o
gokana:
	ctags *.c *.h
	gcc -g -Wall gokana.c kana_tables.o -o gokana
