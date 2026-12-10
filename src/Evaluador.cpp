#include "../include/Evaluador.h"
#include <cmath>
#include <stdexcept>

namespace calculo{
    static double aplicarFuncion(const std::string& nombre, double v) {
        if (nombre == "sin")  return std::sin(v);
        if (nombre == "cos")  return std::cos(v);
        if (nombre == "tan")  return std::tan(v);
        if (nombre == "sinh")  return std::sinh(v);
        if (nombre == "cosh")  return std::cosh(v);
        if (nombre == "tanh")  return std::tanh(v);
        if (nombre == "ln")   return std::log(v);
        if (nombre == "exp")  return std::exp(v);
        if (nombre == "sqrt") return std::sqrt(v);
        if (nombre == "abs")  return std::fabs(v);
        throw std::runtime_error("Funcion desconocida: " + nombre);
        }

    double evaluar(const NodoPtr& nodo, double x) {
        switch (nodo->tipo) {
            case TipoNodo::Numero:   return nodo->valor;
            case TipoNodo::Variable: return x;

            case TipoNodo::Suma:           return evaluar(nodo->izq, x) + evaluar(nodo->der, x);
            case TipoNodo::Resta:          return evaluar(nodo->izq, x) - evaluar(nodo->der, x);
            case TipoNodo::Multiplicacion: return evaluar(nodo->izq, x) * evaluar(nodo->der, x);
            case TipoNodo::Division:       return evaluar(nodo->izq, x) / evaluar(nodo->der, x);
            case TipoNodo::Potencia:       return std::pow(evaluar(nodo->izq, x), evaluar(nodo->der, x));

            case TipoNodo::Negativo: return -evaluar(nodo->izq, x);
            case TipoNodo::Funcion:  return aplicarFuncion(nodo->funcion, evaluar(nodo->izq, x));
            }
        throw std::runtime_error("Tipo de nodo desconocido");
    }
}

