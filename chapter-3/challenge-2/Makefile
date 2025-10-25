# Consider learning cmake and using clang... more portability?
CC = gcc
CFLAGS=-Wall 

SOURCES = finite-difference.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = $(SOURCES:.c=)

all: $(TARGET) 

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) 

run:
	./$(TARGET)

.PHONY: clean run