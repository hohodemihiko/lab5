all:
	gcc main.c garden.c storage.c -o garden

run: all
	./garden

clean:
	rm -f garden
