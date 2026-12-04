hello.exe: main.o generation.o statistics.o input.o
	gcc main.o generation.o statistics.o input.o -o hello.exe

main.o: main.c
	gcc -c main.c -o main.o

generation.o: generation.c
	gcc -c generation.c -o generation.o

statistics.o: statistics.c
	gcc -c statistics.c -o statistics.o

input.o: input.c
	gcc -c input.c -o input.o

run: hello.exe
	./hello.exe

clean:
	rm -f hello.exe *.o