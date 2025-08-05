CC = gcc
CFLAGS = -Wall -O2 -pthread
OBJS = main.o generator.o wordlist.o utils.o

all: pwd-cracker

pwd-cracker: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f *.o pwd-cracker
