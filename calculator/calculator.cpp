#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <iomanip>

class MultiplicativeCalculator {
private:
    enum class Operation {
        MULTIPLY,    // умножение
        DIVIDE,      // деление
        UNKNOWN
    };

    Operation parseOperation(const std::string& opStr) {
        if (opStr == "multiply" || opStr == "mul") {
            return Operation::MULTIPLY;
        } else if (opStr == "divide" || opStr == "div") {
            return Operation::DIVIDE;
        } else {
            return Operation::UNKNOWN;
        }
    }

    double convertToDouble(const std::string& str) {
        try {
            return std::stod(str);
        } catch (const std::invalid_argument& e) {
            throw std::runtime_error("Ошибка: '" + str + "' не является числом");
        } catch (const std::out_of_range& e) {
            throw std::runtime_error("Ошибка: число '" + str + "' выходит за пределы диапазона");
        }
    }

    void validateOperands(const std::vector<double>& operands, Operation operation) {
        if (operands.size() < 2 || operands.size() > 4) {
            throw std::runtime_error("Ошибка: количество операндов должно быть от 2 до 4");
        }
        
        if (operation == Operation::DIVIDE) {
            for (size_t i = 1; i < operands.size(); ++i) {
                if (operands[i] == 0) {
                    throw std::runtime_error("Ошибка: деление на ноль недопустимо");
                }
            }
        }
    }

    void printHelp() {
        std::cout << "Мультипликативный калькулятор\n";
        std::cout << "==============================\n";
        std::cout << "Использование:\n";
        std::cout << "  calculator -o <операция> <операнд1> <операнд2> ... <операндN>\n";
        std::cout << "  calculator --operation <операция> <операнд1> <операнд2> ... <операндN>\n";
        std::cout << "\nПоддерживаемые операции:\n";
        std::cout << "  multiply, mul - умножение всех операндов\n";
        std::cout << "  divide, div   - деление первого операнда на все остальные\n";
        std::cout << "\nПараметры:\n";
        std::cout << "  -o, --operation  задает операцию (обязательный параметр)\n";
        std::cout << "  операнды         вещественные числа (2-4 штуки, обязательные)\n";
        std::cout << "\nМатематические ограничения:\n";
        std::cout << "  - Деление на ноль недопустимо\n";
        std::cout << "\nПримеры:\n";
        std::cout << "  calculator -o multiply 2 3 4\n";
        std::cout << "  calculator --operation mul 5 2\n";
        std::cout << "  calculator -o divide 100 2 5\n";
        std::cout << "  calculator --operation div 64 4 2 2\n";
    }

    void performMultiplication(const std::vector<double>& operands) {
        double result = 1.0;
        std::cout << "Результат умножения: ";
        
        for (size_t i = 0; i < operands.size(); ++i) {
            result *= operands[i];
            std::cout << operands[i];
            if (i < operands.size() - 1) {
                std::cout << " × ";
            }
        }
        
        std::cout << " = " << std::fixed << std::setprecision(6) << result << std::endl;
    }

    void performDivision(const std::vector<double>& operands) {
        double result = operands[0];
        std::cout << "Результат деления: " << operands[0];
        
        for (size_t i = 1; i < operands.size(); ++i) {
            result /= operands[i];
            std::cout << " ÷ " << operands[i];
        }
        
        std::cout << " = " << std::fixed << std::setprecision(6) << result << std::endl;
    }

public:
    int run(int argc, char* argv[]) {
        // Проверка на отсутствие параметров
        if (argc == 1) {
            printHelp();
            return 0;
        }

        std::string operationStr;
        std::vector<double> operands;

        // Парсинг аргументов командной строки
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            
            if (arg == "-o" || arg == "--operation") {
                if (i + 1 < argc) {
                    operationStr = argv[++i];
                } else {
                    std::cerr << "Ошибка: отсутствует значение для параметра " << arg << "\n\n";
                    printHelp();
                    return 1;
                }
            } else if (arg == "-h" || arg == "--help") {
                printHelp();
                return 0;
            } else if (arg.find("-") == 0) {
                std::cerr << "Ошибка: неизвестный параметр '" << arg << "'\n\n";
                printHelp();
                return 1;
            } else {
                // Пытаемся интерпретировать как число
                try {
                    operands.push_back(convertToDouble(arg));
                } catch (const std::runtime_error& e) {
                    std::cerr << e.what() << "\n";
                    return 1;
                }
            }
        }

        // Проверка наличия операции
        if (operationStr.empty()) {
            std::cerr << "Ошибка: не указана операция\n";
            std::cerr << "Используйте -o или --operation для указания операции\n\n";
            printHelp();
            return 1;
        }

        // Парсинг операции
        Operation operation = parseOperation(operationStr);
        if (operation == Operation::UNKNOWN) {
            std::cerr << "Ошибка: неизвестная операция '" << operationStr << "'\n";
            std::cerr << "Доступные операции: multiply, mul, divide, div\n\n";
            printHelp();
            return 1;
        }

        // Проверка операндов
        try {
            validateOperands(operands, operation);
        } catch (const std::runtime_error& e) {
            std::cerr << e.what() << "\n\n";
            printHelp();
            return 1;
        }

        // Выполнение вычислений
        try {
            switch (operation) {
                case Operation::MULTIPLY:
                    performMultiplication(operands);
                    break;
                    
                case Operation::DIVIDE:
                    performDivision(operands);
                    break;
                    
                default:
                    throw std::runtime_error("Неизвестная операция");
            }
            
        } catch (const std::exception& e) {
            std::cerr << "Математическая ошибка: " << e.what() << "\n";
            return 1;
        }

        return 0;
    }
};

int main(int argc, char* argv[]) {
    MultiplicativeCalculator calculator;
    return calculator.run(argc, argv);
}