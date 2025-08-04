all:
	gcc main.c veb.c -o main.bin -lm

clean:
	rm -rf *.o main.bin
