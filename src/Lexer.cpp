#include "../include/Lexer.h"
#include <cctype>
#include <stdexcept>
#include <cmath>
#include <set>
#include <utility>
#include <map>

namespace calculo{
    Lexer::Lexer(std::string entrada) : entrada_(std::move(entrada)) {}
    std::vector<Token> Lexer::tokenizar(){
        std::vector<Token> tokens;
        pos_=0;

        while (pos_ < entrada_.size()) {
            char c = entrada_[pos_];

            if (std::isspace(static_cast<unsigned char>(c))) { pos_++; continue; }

            Token actual(tipoToken::Fin);

            if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
                actual = leerNumero();
            } else if (std::isalpha(static_cast<unsigned char>(c))) {
                actual = leerPalabra();
            } else if (std::string("+-*/^").find(c) != std::string::npos) {
                actual = Token(tipoToken::Operador, std::string(1, c));
                pos_++;
            } else if (c == '(') {
                actual = Token(tipoToken::ParentesisIzq, "(");
                pos_++;
            } else if (c == ')') {
                actual = Token(tipoToken::ParentesisDer, ")");
                pos_++;
            } else {
                throw std::runtime_error(std::string("Caracter no valido: ") + c);
            }

            if (!tokens.empty() && necesitaMultiplicacion(tokens.back(), actual))
                tokens.push_back(Token(tipoToken::Operador, "*"));

            tokens.push_back(actual);
        }
        tokens.push_back(Token(tipoToken::Fin));
        return tokens;
    }

    Token Lexer::leerNumero() {
        size_t inicio = pos_;
        while (pos_ < entrada_.size() && (std::isdigit(static_cast<unsigned char>(entrada_[pos_])) || entrada_[pos_] == '.'))
            pos_++;
        std::string texto = entrada_.substr(inicio, pos_ - inicio);
        return Token(tipoToken::Numero, texto, std::stod(texto));
    }

    static std::string normalizarNombre(const std::string& p) {
        static const std::map<std::string, std::string> alias = {
            {"sen", "sin"}, {"tg", "tan"}, {"ctg", "cot"}, {"cotg", "cot"},
            {"arcsin", "asin"}, {"arcsen", "asin"}, {"arccos", "acos"},
            {"arctan", "atan"}, {"arctg", "atan"},
            {"arccot", "acot"}, {"arcctg", "acot"}, {"arccotg", "acot"}
        };
        auto it = alias.find(p);
        return it != alias.end() ? it->second : p;
    }

    Token Lexer::leerPalabra() {
        size_t inicio = pos_;
        while (pos_ < entrada_.size() && std::isalpha(static_cast<unsigned char>(entrada_[pos_])))
            pos_++;

        std::string palabra = normalizarNombre(entrada_.substr(inicio, pos_ - inicio));

        if (palabra == "x")  return Token(tipoToken::Variable, palabra);
        if (palabra == "pi") return Token(tipoToken::Numero, palabra, std::acos(-1.0));
        if (palabra == "e")  return Token(tipoToken::Numero, palabra, std::exp(1.0));
        if (esFuncion(palabra)) return Token(tipoToken::Funcion, palabra);

        throw std::runtime_error("Palabra no reconocida: " + palabra);
    }

    bool Lexer::esFuncion(const std::string& palabra) const {
        static const std::set<std::string> funciones =
            {"sin", "cos", "tan", "cot", "asin", "acos", "atan", "acot",
            "ln", "log", "exp", "sqrt", "abs"};
        return funciones.count(palabra) > 0;
    }

    bool Lexer::necesitaMultiplicacion(const Token& anterior, const Token& actual) const {
        bool izquierdaOk = anterior.tipo == tipoToken::Numero ||
                           anterior.tipo == tipoToken::Variable ||
                           anterior.tipo == tipoToken::ParentesisDer;

        bool derechaOk = actual.tipo == tipoToken::Numero ||
                         actual.tipo == tipoToken::Variable ||
                         actual.tipo == tipoToken::Funcion ||
                         actual.tipo == tipoToken::ParentesisIzq;

        if (anterior.tipo == tipoToken::Numero && actual.tipo == tipoToken::Numero)
            return false;

        return izquierdaOk && derechaOk;
    }
}
