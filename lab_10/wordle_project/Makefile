CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = wordle
OBJS = main.o dictionary.o ui.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c game.h
	$(CC) $(CFLAGS) -c main.c

dictionary.o: dictionary.c game.h
	$(CC) $(CFLAGS) -c dictionary.c

ui.o: ui.c game.h
	$(CC) $(CFLAGS) -c ui.c

clean:
	rm -f *.o $(TARGET) $(TARGET).exe

