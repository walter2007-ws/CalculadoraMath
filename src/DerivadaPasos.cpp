#include "../include/DerivadaPasos.h"
#include "../include/Derivada.h"
#include "../include/Simplificador.h"
#include "../include/Utilidades.h"
#include <sstream>

namespace calculo {

    static bool esHoja(const NodoPtr& n) {
        return n->tipo == TipoNodo::Numero || n->tipo == TipoNodo::Variable;
    }

    static bool dependeDeX(const NodoPtr& n) {
        if (!n) return false;
        if (n->tipo == TipoNodo::Variable) return true;
        return dependeDeX(n->izq) || dependeDeX(n->der);
    }

    static std::string der(const NodoPtr& n) { return aTexto(derivar(n)); }

    static std::string reglaFuncion(const std::string& n) {
        if (n == "sin")  return "(sin u)' = cos(u) * u'";
        if (n == "cos")  return "(cos u)' = -sin(u) * u'";
        if (n == "tan")  return "(tan u)' = u' / cos(u)^2";
        if (n == "cot")  return "(cot u)' = -u' / sin(u)^2";
        if (n == "asin") return "(asin u)' = u' / sqrt(1 - u^2)";
        if (n == "acos") return "(acos u)' = -u' / sqrt(1 - u^2)";
        if (n == "atan") return "(atan u)' = u' / (1 + u^2)";
        if (n == "acot") return "(acot u)' = -u' / (1 + u^2)";
        if (n == "ln")   return "(ln u)' = u' / u";
        if (n == "log")  return "(log u)' = u' / (u * ln(10))";
        if (n == "exp")  return "(exp u)' = exp(u) * u'";
        if (n == "sqrt") return "(sqrt u)' = u' / (2 * sqrt(u))";
        if (n == "abs")  return "(abs u)' = u * u' / abs(u)";
        return "";
    }

    static void recorrer(const NodoPtr& f, int nivel, std::vector<Paso>& out,
                         const std::string& etiqueta = "") {
        auto add = [&](int n, const std::string& t) { out.push_back({n, t}); };
        const int sub = nivel + 1;

        add(nivel, etiqueta.empty() ? "Derivar: " + aTexto(f)
                                    : "Derivar " + etiqueta + " = " + aTexto(f));

        if (f->tipo == TipoNodo::Numero) {
            add(sub, "Regla de la constante: (c)' = 0");
            add(sub, "Resultado: 0");
            return;
        }
        if (f->tipo == TipoNodo::Variable) {
            add(sub, "Regla de la variable: (x)' = 1");
            add(sub, "Resultado: 1");
            return;
        }

        const NodoPtr& u = f->izq;
        const NodoPtr& v = f->der;   

        switch (f->tipo) {
            case TipoNodo::Suma:
                add(sub, "Regla de la suma: (u + v)' = u' + v'"); break;
            case TipoNodo::Resta:
                add(sub, "Regla de la resta: (u - v)' = u' - v'"); break;
            case TipoNodo::Negativo:
                add(sub, "Regla del signo: (-u)' = -(u')"); break;
            case TipoNodo::Multiplicacion:
                add(sub, "Regla del producto: (u * v)' = u' * v + u * v'"); break;
            case TipoNodo::Division:
                add(sub, "Regla del cociente: (u / v)' = (u' * v - u * v') / v^2"); break;
            case TipoNodo::Potencia:
                if (!dependeDeX(v))
                    add(sub, "Regla de la potencia: (u^n)' = n * u^(n-1) * u'");
                else if (!dependeDeX(u))
                    add(sub, "Regla de la exponencial: (a^v)' = a^v * ln(a) * v'");
                else
                    add(sub, "Derivacion logaritmica: (u^v)' = u^v * (v' * ln(u) + v * u' / u)");
                break;
            case TipoNodo::Funcion:
                add(sub, "Regla de la cadena: " + reglaFuncion(f->funcion)); break;
            default: break;
        }

        std::string con = "con u = " + aTexto(u);
        if (v) con += ",  v = " + aTexto(v);
        add(sub, con);

        if (!esHoja(u) && dependeDeX(u)) recorrer(u, sub, out, "u");
        if (v && !esHoja(v) && dependeDeX(v)) recorrer(v, sub, out, "v");

        std::string ders = "u' = " + der(u);
        if (v) ders += ",  v' = " + der(v);
        add(sub, ders);

        std::string crudo = aTexto(derivarCrudo(f));
        std::string simp  = aTexto(derivar(f));
        if (crudo != simp) add(sub, "Sustituyendo: " + crudo);
        add(sub, "Resultado: " + simp);
    }

    Derivacion derivarConPasos(const NodoPtr& f) {
        Derivacion d;
        d.crudo = derivarCrudo(f);
        d.simplificado = simplificar(d.crudo);
        recorrer(f, 0, d.pasos);
        return d;
    }

    std::string formatearPasos(const Derivacion& d) {
        std::ostringstream ss;
        for (const Paso& p : d.pasos)
            ss << std::string(p.nivel * 3, ' ') << p.texto << "\n";
        ss << "\nf'(x) = " << aTexto(d.simplificado) << "\n";
        return ss.str();
    }
}