TARGET = main
BOARD = atmega328P
PORT = COM3

CC = avr-gcc
INCDIR = C:\Users\shinj\Desktop\3-1\EELAB\AVR\include
LIBDIR = C:\Users\shinj\Desktop\3-1\EELAB\AVR\lib
#CC = gcc

CFLAGS = -g -Os -mmcu=$(BOARD) -I$(INCDIR)
LFLAGS = -g -mmcu=$(BOARD) -I$(INCDIR) -L$(LIBDIR) -lmystdio

SRCS = $(wildcard ./*.c)
OBJS = $(SRCS:.c=.o)

$(TARGET).hex: $(TARGET)
	avr-objcopy -O ihex -R .eeprom $(TARGET) $(TARGET).hex

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LFLAGS)

clean:
	rm -f *.o
	rm -f $(TARGET).hex $(TARGET)

flash:
	C:\Users\shinj\Desktop\3-1\EELAB\utils\avrdude -F -V -carduino -p$(BOARD) -P$(PORT) -D -U flash:w:$(TARGET).hex

