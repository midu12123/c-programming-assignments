CC=gcc
CFLAGS=-I. -lm
DEPS = head.h
OBJ = main.o funcoes.o 

%.o: %.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

rotas2024: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS)
