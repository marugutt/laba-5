CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = airbase
OBJS = main.o aircraft.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c aircraft.h
	$(CC) $(CFLAGS) -c main.c

aircraft.o: aircraft.c aircraft.h
	$(CC) $(CFLAGS) -c aircraft.c

clean:
	rm -f *.o $(TARGET)
