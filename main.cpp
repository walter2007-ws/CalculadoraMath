#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include "include/Lexer.h"
#include "include/Parser_App.h"

using namespace calculo;

// Convierte el arbol a texto con parentesis completos
std::string aTexto(const NodoPtr& n) {
    switch (n->tipo) {
        case TipoNodo::Numero: {
            std::ostringstream ss;
            ss << n->valor;
            return ss.str();
        }
        case TipoNodo::Variable:       return "x";
        case TipoNodo::Suma:           return "(" + aTexto(n->izq) + " + " + aTexto(n->der) + ")";
        case TipoNodo::Resta:          return "(" + aTexto(n->izq) + " - " + aTexto(n->der) + ")";
        case TipoNodo::Multiplicacion: return "(" + aTexto(n->izq) + " * " + aTexto(n->der) + ")";
        case TipoNodo::Division:       return "(" + aTexto(n->izq) + " / " + aTexto(n->der) + ")";
        case TipoNodo::Potencia:       return "(" + aTexto(n->izq) + " ^ " + aTexto(n->der) + ")";
        case TipoNodo::Negativo:       return "-(" + aTexto(n->izq) + ")";
        case TipoNodo::Funcion:        return n->funcion + "(" + aTexto(n->izq) + ")";
    }
    return "?";
}

int main() {
    std::vector<std::string> casos = {
        "2 + 3x",
        "10 - 3 - 2",
        "2^3^2",
        "-x^2",
        "(x^2 - 1)/(x - 1)",
        "sin(x)cos(x)",
        "2 3",        // debe dar error
        "(x + 1",     // debe dar error
        "sin x"       // debe dar error
    };

    for (const std::string& caso : casos) {
        std::cout << caso << "   =>   ";
        try {
            Lexer lexer(caso);
            Parser parser(lexer.tokenizar());
            NodoPtr arbol = parser.parsear();
            std::cout << aTexto(arbol) << "\n";
        } catch (const std::runtime_error& e) {
            std::cout << "ERROR: " << e.what() << "\n";
        }
    }
    return 0;
}