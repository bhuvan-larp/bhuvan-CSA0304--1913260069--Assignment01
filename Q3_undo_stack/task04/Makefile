# Run from the question folder:  make -f task04/Makefile
CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -Icommon
B      = build

$(B)/editor: $(B)/stack.o $(B)/main.o
	$(CC) $^ -o $@

$(B)/stack.o: common/stack.c common/stack.h | $(B)
	$(CC) $(CFLAGS) -c $< -o $@

$(B)/main.o: task03/main.c common/stack.h | $(B)
	$(CC) $(CFLAGS) -c $< -o $@

$(B):
	mkdir -p $(B)

clean:
	rm -f $(B)/stack.o $(B)/main.o $(B)/editor
