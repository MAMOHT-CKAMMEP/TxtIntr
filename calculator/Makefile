.PHONY: all clean test

TARGET = calculator
SRC = main.cpp
CC = g++
CFLAGS = -Wall -g -std=c++11
LIBS = 

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET) *.o

test: $(TARGET)
	@echo "=== Тест 1: Справка ==="
	./$(TARGET)
	@echo ""
	
	@echo "=== Тест 2: Среднее арифметическое (7 чисел) ==="
	./$(TARGET) -o mean 1 2 3 4 5 6 7
	@echo ""
	
	@echo "=== Тест 3: Медиана (8 чисел) ==="
	./$(TARGET) --operation median 10 20 30 40 50 60 70 80
	@echo ""
	
	@echo "=== Тест 4: Медиана (9 чисел) ==="
	./$(TARGET) -o median 5 15 25 35 45 55 65 75 85
	@echo ""
	
	@echo "=== Тест 5: Ошибка - мало чисел ==="
	./$(TARGET) -o mean 1 2 3 4 5 6
	@echo ""
	
	@echo "=== Тест 6: Ошибка - много чисел ==="
	./$(TARGET) -o median 1 2 3 4 5 6 7 8 9 10