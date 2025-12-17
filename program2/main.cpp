#include "DynamicLoader.hpp"
#include <iostream>
#include <string>
#include <sstream>

int main() {
    DynamicLoader loader;
    
    std::string currentLib = "./contract1.so";
    if (!loader.Load(currentLib)) {
        std::cerr << "Ошибка загрузки " << currentLib << ": " << loader.Error() << std::endl;
        return 1;
    }
    
    std::cout << "Program 2: Динамическая загрузка библиотек\n";
    std::cout << "Текущая библиотека: " << currentLib << "\n\n";
    std::cout << "Команды:\n";
    std::cout << "  0 - переключить библиотеку (contract1.so <-> contract2.so)\n";
    std::cout << "  1 A B e - вычислить SinIntegral(A, B, e)\n";
    std::cout << "  2 x - вычислить E(x)\n";
    std::cout << "  exit - выход\n\n";
    
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        
        std::istringstream iss(line);
        int cmd;
        if (!(iss >> cmd)) {
            if (line == "exit" || line == "quit") break;
            std::cout << "Неизвестная команда\n";
            continue;
        }
        
        if (cmd == 0) {
            if (currentLib == "./contract1.so") {
                currentLib = "./contract2.so";
            } else {
                currentLib = "./contract1.so";
            }
            
            if (!loader.Load(currentLib)) {
                std::cerr << "Ошибка загрузки " << currentLib << ": " << loader.Error() << std::endl;
                return 1;
            }
            std::cout << "Переключено на: " << currentLib << "\n";
            
        } else if (cmd == 1) {
            float A, B, e;
            if (!(iss >> A >> B >> e)) {
                std::cout << "Ошибка: требуется 3 аргумента (A B e)\n";
                continue;
            }
            float result = loader.SinIntegral(A, B, e);
            std::cout << "SinIntegral(" << A << ", " << B << ", " << e << ") = " << result << "\n";
            
        } else if (cmd == 2) {
            int x;
            if (!(iss >> x)) {
                std::cout << "Ошибка: требуется 1 аргумент (x)\n";
                continue;
            }
            float result = loader.E(x);
            std::cout << "E(" << x << ") = " << result << "\n";
            
        } else {
            std::cout << "Неизвестная команда: " << cmd << "\n";
        }
    }
    
    std::cout << "Программа завершена\n";
    return 0;
}
