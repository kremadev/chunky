# ChunkY Makefile

OBJS=main.o fetch.o
LDLIBS=-ltls
CFLAGS=-Wall -Wextra
OUT=chunky

.PHONY: $(OUT) clean run

$(OUT): $(OBJS)
	@gcc -o $@ $^ $(LDLIBS)

main.o: main.c
	@gcc -o $@ $^ $(CFLAGS)
	
fetch.o: fetch.c fetch.h
	@gcc -o $@ $< $(CFLAGS)

run:
	@$(MAKE)
	@./$(OUT)

clean:
	@rm -rf build $(OUT) *.o
