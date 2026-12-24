CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = desen_arama
SRCS = src/main.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o src/*.o
