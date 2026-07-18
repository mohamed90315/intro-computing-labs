CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -O2
LIBS = -lm

SRC = src/main.c src/common.c src/env_loader.c src/assignments.c src/gpa.c
OBJ = $(SRC:.c=.o)
TARGET = app

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o app app.exe
