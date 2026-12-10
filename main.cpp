#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "include/Utilidades.h"
#include "include/Evaluador.h"
#include "include/Derivada.h"

using namespace calculo;

struct Caso {
    std::string expresion;
    double x;
};

int main() {
    std::vector<std::string> casos = {
    "x^3 + 2x", "3x^2", "x*sin(x)", "1/x", "sin(x^2)", "2^x", "x^x",
    "e^x", "ln(x)", "log(x)", "ln(x)/ln(2)",
    "tg(x)", "cotg(x)", "sen(x)",
    "arcsin(x)", "arccos(x)", "arctg(x)", "arccot(x)"
    };

    double h = 1e-6, x0 = 0.5;
    for (const std::string& c : casos) {
        NodoPtr f = parsearTexto(c);
        double aprox  = (evaluar(f, x0 + h) - evaluar(f, x0 - h)) / (2 * h);
        double exacta = evaluar(derivar(f), x0);
        std::cout << c << "  =>  " << aTexto(derivar(f))
                << "   (aprox " << aprox << ", exacta " << exacta << ")\n";
    }
    return 0;
}