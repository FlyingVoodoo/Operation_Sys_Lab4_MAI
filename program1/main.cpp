#include <iostream>
#include "sinintegral.hpp"
#include "calcE.hpp"

int main() {
    std::cout << "Program 1: Статическая линковка с contract1\n";
    std::cout << "Реализации: SinIntegral (метод прямоугольников), E (формула (1+1/x)^x)\n\n";
    
    float A, B, e;
    std::cout << "Введите A, B, e для SinIntegral: ";
    std::cin >> A >> B >> e;
    float integral = SinIntegral(A, B, e);
    std::cout << "SinIntegral(" << A << ", " << B << ", " << e << ") = " << integral << "\n\n";
    
    int x;
    std::cout << "Введите x для E: ";
    std::cin >> x;
    float e_value = E(x);
    std::cout << "E(" << x << ") = " << e_value << "\n";
    
    return 0;
}
