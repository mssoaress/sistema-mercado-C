CC = clang
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -g

mercado: *.c *.h
	mkdir -p bin
	$(CC) $(CFLAGS) *.c -o bin/mercado

run: mercado
	./bin/mercado

clean:
	rm -rf bin
