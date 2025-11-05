CC = gcc
CFLAGS = -Wall -g
TARGET = problema1
SOURCES = main.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET) $(OBJECTS)
