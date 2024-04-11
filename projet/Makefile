CFLAGS = -O3 `sdl2-config --cflags`
LDFLAGS = `sdl2-config --libs` -lSDL2_ttf -lm

INC = sdl2-light.h logique.h graphique.h data.h sdl2-ttf-light.h
SRC = main.c sdl2-light.c logique.c graphique.c sdl2-ttf-light.c
OBJ = $(SRC:%.c=%.o)

SRC_TEST = tests.c logique.c
OBJ_TEST = $(SRC_TEST:%.c=%.o)

PROG = spacebattle
TEST_PROG = test

%.o: %.c $(INC)
	gcc $(CFLAGS) -c $<

spacebattle: $(OBJ)
	gcc $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(PROG)

$(TEST_PROG): $(OBJ_TEST)
	gcc $(CFLAGS) $(OBJ_TEST) $(LDFLAGS) -o $(TEST_PROG)

doc: $(PROG)
	doxygen ./$(PROG)
	make -C latex

clean:
	rm -f *~ *.o $(PROG) $(TEST_PROG)
	rm -rf latex html
