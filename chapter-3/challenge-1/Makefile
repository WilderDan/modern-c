# Consider learning cmake and using clang... more portability?
CC = gcc
CFLAGS=-Wall 

SOURCES = sort.c array.c
HEADERS = array.h
OBJECTS = $(SOURCES:.c=.o)
TARGET = sort

all: $(TARGET) 

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) 

.PHONY: clean