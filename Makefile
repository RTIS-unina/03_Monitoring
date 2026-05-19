CC = gcc
CFLAGS = -Wall -pthread
LDFLAGS = -lrt -lpthread

TARGET = deadline-miss-detection
SRC = deadline-miss-detection.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDFLAGS)

clean:
	rm -f $(TARGET)

.PHONY: all clean run
