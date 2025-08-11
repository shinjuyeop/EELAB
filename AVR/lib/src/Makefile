LIBNAME = mystdio
BOARD = atmega328P

CC = avr-gcc
INCDIR = C:\Users\shinj\Desktop\3-1\EELAB\AVR\include

CFLAGS = -g -Os -mmcu=$(BOARD) -I$(INCDIR)

SRCS = $(wildcard ./*.c)
OBJS = $(SRCS:.c=.o)

all: $(OBJS)
	avr-ar -ruv lib$(LIBNAME).a $^
	cp lib$(LIBNAME).a ..

$(OBJS): $(SRCS)
	$(CC) -c $^ $(CFLAGS)

clean:
	rm *.o
	rm *.a
