CC     = gcc
CFLAGS = -Wall -Wextra -g
LIBS   = -lSDL2 -lSDL2_image -lSDL2_ttf
SRC    = main.c joueur.c bullet.c character_select.c
OBJ    = $(SRC:.c=.o)
EXEC   = jeu

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC) $(LIBS)

%.o: %.c header.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

run: $(EXEC)
	./$(EXEC)
