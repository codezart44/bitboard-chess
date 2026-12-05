CC = gcc
CFLAGS = -std=c23 -Wall -Wextra -g -O0 -MMD -MP
CPPFLAGS = -Iinclude

.DEFAULT_GOAL := all

SRC = $(wildcard src/*.c src/core/*.c src/engine/*.c src/utils/*.c)
OBJ = $(SRC:.c=.o)
DEP = $(OBJ:.o=.d)
EXEC = chess

LIBR_OBJ = $(filter-out src/main.o, $(OBJ))

$(EXEC): $(OBJ)  # target: prerequisites
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

-include $(DEP) # header dependencies

all: $(EXEC)

run: $(EXEC)
	@./$(EXEC)

clean:
	rm -f $(OBJ) $(DEP) $(EXEC)

.PHONY: all run clean
