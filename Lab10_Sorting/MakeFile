CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
TARGET = sorting_app.exe

SRCS = main.c module1.c module2.c module3.c module4.c
HEADERS = types.h module1.h module2.h module3.h module4.h

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) sorting_app *.o data.txt report.txt

.PHONY: all run clean
