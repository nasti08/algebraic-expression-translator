#include "translator.h"

#include <exception>
#include <iostream>
#include <string>

int main() {
    std::cout << "Enter an expression with numbers, + - * / and brackets: ";
    std::string expression;
    if (!std::getline(std::cin, expression))
        return 1;

    try {
        Translator translator(expression);
        std::cout << "Result: " << translator.calculate() << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
