TARGET = main
CC = gcc
CFLAGS = -Wall -Os -I.
SRCS = $(wildcard ./*.c)
OBJS = $(SRCS:.c=.o)

$(TARGET) : $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm *.o
	rm $(TARGET)
