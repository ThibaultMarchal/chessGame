# CFLAGS_TOTAL pour la compilation des .o
FULL_CFLAGS := $(CFLAGS) $(SDL_CFLAGS)
LDLIBS := $(shell sdl2-config --libs) -lSDL2_image -lpng -ljpeg

# Exécutable final
TARGET  := test
SRC := src/main.c src/specification.c src/graphique.c src/algo_joueur.c
OBJ := $(SRC:.c=.o)


.PHONY: all clean

all: $(TARGET)

# --- 2. Règle de Liaison (Création de l'exécutable) ---
# UTILISER LDLIBS qui contient TOUS les drapeaux nécessaires.
test : $(OBJ)
	$(CC) -o $@ $(OBJ) $(LDLIBS)


# --- 3. Règle générique de Compilation (.o) ---
# UTILISER FULL_CFLAGS qui contient TOUS les chemins d'en-têtes nécessaires.
src/%.o: src/%.c
	$(CC) $(FULL_CFLAGS) -c $< -o $@

# Dépendances explicites (simplifiées, car `inc/%.h` est géré par la règle générique)
src/main.o: inc/specification.h
src/specification.o: inc/specification.h
src/graphique.o: inc/graphique.h
src/algo_joueur.o: inc/algo_joueur.h

clean:
	rm -f $(OBJ) $(TARGET)