# Consider learning cmake and using clang... more portability?
CC = gcc
CFLAGS=-std=c17 -Wall 

SOURCES_1 = getting-started.c
OBJECTS_1 = $(SOURCES_1:.c=.o)
TARGET_1 = $(SOURCES_1:.c=)

SOURCES_2 = bad.c
OBJECTS_2 = $(SOURCES_2:.c=.o)
TARGET_2= $(SOURCES_2:.c=)

all: $(TARGET_1) $(TARGET_2)

$(TARGET_1): $(OBJECTS_1)
	$(CC) $(OBJECTS_1) -lm -o $(TARGET_1)

$(TARGET_2): $(OBJECTS_2)
	$(CC) $(OBJECTS_1) -lm -o $(TARGET_2)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS_1) $(TARGET_1) $(OBJECTS_2) $(TARGET_2)

.PHONY: clean