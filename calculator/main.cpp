#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <iomanip>

// Функция для вычисления среднего арифметического
double calculateMean(const std::vector<double>& numbers) {
    double sum = 0.0;
    for (double num : numbers) {
        sum += num;
    }
    return sum / numbers.size();
}

// Функция для вычисления медианы
double calculateMedian(std::vector<double> numbers) {
    // Сортируем копию вектора
    std::sort(numbers.begin(), numbers.end());
    
    size_t size = numbers.size();
    if (size % 2 == 0) {
        // Четное количество элементов
        return (numbers[size/2 - 1] + numbers[size/2]) / 2.0;
    } else {
        // Нечетное количество элементов
        return numbers[size/2];
    }
}

// Функция для вывода справки
void printHelp() {
    std::cout << "Статистический калькулятор\n";
    std::cout << "Использование:\n";
    std::cout << "  calculator -o <операция> [операнды...]\n";
    std::cout << "  calculator --operation <операция> [операнды...]\n\n";
    
    std::cout << "Поддерживаемые операции:\n";
    std::cout << "  mean     - Среднее арифметическое\n";
    std::cout << "  median   - Медиана\n\n";
    
    std::cout << "Параметры:\n";
    std::cout << "  -o, --operation  Операция для выполнения (обязательный)\n";
    std::cout << "  операнды         7-9 чисел для вычислений (обязательные)\n\n";
    
    std::cout << "Примеры:\n";
    std::cout << "  calculator -o mean 1 2 3 4 5 6 7\n";
    std::cout << "  calculator --operation median 10 20 30 40 50 60 70 80 90\n";
}

// Функция для проверки количества операндов
bool validateOperandCount(size_t count) {
    return count >= 7 && count <= 9;
}

int main(int argc, char* argv[]) {
    // Если нет параметров - выводим справку
    if (argc == 1) {
        printHelp();
        return 0;
    }
    
    std::string operation;
    std::vector<double> numbers;
    
    // Парсинг аргументов командной строки
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        
        if (arg == "-o" || arg == "--operation") {
            // Следующий аргумент - название операции
            if (i + 1 < argc) {
                operation = argv[++i];
            } else {
                std::cerr << "Ошибка: после " << arg << " должно следовать название операции\n";
                return 1;
            }
        } else {
            // Пытаемся преобразовать в число
            try {
                double num = std::stod(arg);
                numbers.push_back(num);
            } catch (const std::exception& e) {
                std::cerr << "Ошибка: неверный формат числа: " << arg << "\n";
                return 1;
            }
        }
    }
    
    // Проверка обязательных параметров
    if (operation.empty()) {
        std::cerr << "Ошибка: не указана операция\n";
        std::cout << "Используйте --help для справки\n";
        return 1;
    }
    
    if (!validateOperandCount(numbers.size())) {
        std::cerr << "Ошибка: количество операндов должно быть от 7 до 9. Получено: " 
                  << numbers.size() << "\n";
        return 1;
    }
    
    // Выполнение операции
    double result;
    
    if (operation == "mean") {
        result = calculateMean(numbers);
        std::cout << "Среднее арифметическое: ";
    } else if (operation == "median") {
        result = calculateMedian(numbers);
        std::cout << "Медиана: ";
    } else {
        std::cerr << "Ошибка: неизвестная операция: " << operation << "\n";
        std::cout << "Поддерживаемые операции: mean, median\n";
        return 1;
    }
    
    // Вывод результата
    std::cout << std::fixed << std::setprecision(2) << result << "\n";
    
    // Дополнительная информация (опционально)
    std::cout << "Обработано чисел: " << numbers.size() << "\n";
    std::cout << "Исходные данные: ";
    for (size_t i = 0; i < numbers.size(); i++) {
        std::cout << numbers[i];
        if (i < numbers.size() - 1) std::cout << ", ";
    }
    std::cout << "\n";
    
    return 0;
}