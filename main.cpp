#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "include/Lexer.h"
#include "include/Parser_App.h"
#include "include/Evaluador.h"

using namespace calculo;

struct Caso {
    std::string expresion;
    double x;
};

int main() {
    std::vector<Caso> casos = {
        {"x^2 + 1", 3},
        {"-x^2", 3},
        {"2^3^2", 0},
        {"sin(pi/2)", 0},
        {"(x^2 - 1)/(x - 1)", 2},
        {"(x^2 - 1)/(x - 1)", 1},
        {"1/x", 0},
        {"sqrt(x)", -1},
        {"ln(x)", 0},
        {"abs(x - 5)", 2},
        {"exp(0) + cos(0)", 0}
    };

    for (const Caso& c : casos) {
        std::cout << c.expresion << "  con x = " << c.x << "   =>   ";
        try {
            Lexer lexer(c.expresion);
            Parser parser(lexer.tokenizar());
            NodoPtr arbol = parser.parsear();
            std::cout << evaluar(arbol, c.x) << "\n";
        } catch (const std::runtime_error& e) {
            std::cout << "ERROR: " << e.what() << "\n";
        }
    }
    return 0;
}