TARGET = main
BOARD = atmega328p
PORT = COM3

CC = avr-g++
INCDIR = C:\Users\shinj\Desktop\3-1\EELAB\AVR\include
LIBDIR = C:\Users\shinj\Desktop\3-1\EELAB\AVR\lib
#CC = gcc

#클럭 설정 전 CFLAGS = -g -Os -mmcu=$(BOARD) -I$(INCDIR)
CFLAGS = -g -Os -mmcu=$(BOARD) -DF_CPU=16000000UL -I$(INCDIR)
LFLAGS = -g -mmcu=$(BOARD) -I$(INCDIR) -L$(LIBDIR) -lmystdio

SRCS = $(wildcard ./*.cpp)
OBJS = $(SRCS:.cpp=.o)

%.o: %.cpp
	$(CC) $(CFLAGS) -c -o $@ $<

$(TARGET).hex: $(TARGET)
	avr-objcopy -O ihex -R .eeprom $(TARGET) $(TARGET).hex

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LFLAGS)

clean:
	rm -f *.o
	rm -f $(TARGET).hex $(TARGET)

#flash:
#	C:\Users\shinj\Desktop\3-1\EELAB\utils\avrdude -F -V -carduino -p$(BOARD) -P$(PORT) -D -U flash:w:$(TARGET).hex

# Flash to COM3
flash: $(TARGET).hex
	C:/Users/shinj/Desktop/3-1/EELAB/utils/avrdude -F -V -carduino -p$(BOARD) -PCOM3 -D -U flash:w:$(TARGET).hex:i

# Flash to COM11
flash-com11: $(TARGET).hex
	C:/Users/shinj/Desktop/3-1/EELAB/utils/avrdude -F -V -carduino -p$(BOARD) -PCOM11 -D -U flash:w:$(TARGET).hex:i

# Flash both
flashall: flash flash-com11