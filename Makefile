# Nome do executável
TARGET = kdtree

# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -O2

# Fontes
SRC = main.c kdtree.c
OBJ = $(SRC:.c=.o)

# Regra padrão
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

# Limpar arquivos gerados
clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean

