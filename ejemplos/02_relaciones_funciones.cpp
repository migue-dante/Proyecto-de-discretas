// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Docente: Luis Germán Toro Pareja
// Número de grupo:
// Proyecto Final
//
// EJEMPLO 2 (ilustrativo, no es la entrega): Relacion y Funcion.
// - Publica ⊆ U × L no es función de U en L (u1 publica dos alojamientos).
// - anf: L → U sí es función (cada alojamiento tiene un solo anfitrión).
// - SeHospedóCon ⊆ U × U es irreflexiva (nadie se hospeda consigo mismo).
// - R4 vista como inyectividad: dos alojamientos con la misma "llave"
//   (anfitrión|precio|descripción) rompen la inyectividad.
//
// Compilar:  g++ -std=c++17 -Wall ejemplos/02_relaciones_funciones.cpp -o ej2

#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Una relación binaria: un conjunto de pares ordenados (a, b).
class Relacion {
protected:
    std::vector<std::pair<std::string, std::string>> pares;

public:
    // ¿(a, b) ∈ R? Recibe: a, b. Devuelve: true si el par está.
    bool contiene(const std::string& a, const std::string& b) const {
        for (const auto& p : pares) {
            if (p.first == a && p.second == b) return true;
        }
        return false;
    }

    // Agrega (a, b) si no está. Recibe: a, b. Devuelve: true si lo agregó.
    bool agregar(const std::string& a, const std::string& b) {
        if (contiene(a, b)) return false;
        pares.push_back(std::make_pair(a, b));
        return true;
    }

    // ¿Es función? ∀a ∀b ∀c ((a,b) ∈ R ∧ (a,c) ∈ R → b = c).
    // Devuelve: true si ningún elemento tiene dos imágenes distintas.
    bool esFuncion() const {
        for (const auto& p : pares) {
            for (const auto& q : pares) {
                if (p.first == q.first && p.second != q.second) return false;
            }
        }
        return true;
    }

    // Irreflexiva: ∀a ((a, a) ∉ R). Devuelve: true si no hay pares (a, a).
    bool esIrreflexiva() const {
        for (const auto& p : pares) {
            if (p.first == p.second) return false;
        }
        return true;
    }

    // Simétrica: ∀a ∀b ((a,b) ∈ R → (b,a) ∈ R). Devuelve: true si lo es.
    bool esSimetrica() const {
        for (const auto& p : pares) {
            if (!contiene(p.second, p.first)) return false;
        }
        return true;
    }
};

// Una función ES una relación con una sola imagen por elemento (herencia).
class Funcion : public Relacion {
public:
    // Agrega (a, b) solo si a todavía no tiene imagen: así nunca deja de ser función.
    // Recibe: a, b. Devuelve: true si lo agregó.
    bool agregar(const std::string& a, const std::string& b) {
        for (const auto& p : pares) {
            if (p.first == a) return false;      // a ya tiene imagen
        }
        return Relacion::agregar(a, b);
    }

    // Evalúa f(a). Recibe: a. Devuelve: su imagen, o "" si a no está en el dominio.
    std::string evaluar(const std::string& a) const {
        for (const auto& p : pares) {
            if (p.first == a) return p.second;
        }
        return "";
    }

    // Inyectiva: ∀a1 ∀a2 (f(a1) = f(a2) → a1 = a2).
    // Recibe: nada. Devuelve: true si dos elementos distintos nunca comparten imagen.
    bool esInyectiva() const {
        for (const auto& p : pares) {
            for (const auto& q : pares) {
                if (p.first != q.first && p.second == q.second) {
                    std::cout << "   contraejemplo: " << p.first << " y " << q.first
                              << " tienen la misma imagen\n";
                    return false;
                }
            }
        }
        return true;
    }
};

// Programa de prueba con los datos del anexo del enunciado.
int main() {
    // Publica ⊆ U × L
    Relacion publica;
    publica.agregar("u1", "a1");
    publica.agregar("u1", "a2");
    publica.agregar("u3", "a3");
    std::cout << "Publica es funcion de U en L? "
              << (publica.esFuncion() ? "si" : "no") << "  (u1 tiene a1 y a2)\n";

    // anf: L → U
    Funcion anf;
    anf.agregar("a1", "u1");
    anf.agregar("a2", "u1");
    anf.agregar("a3", "u3");
    bool repetido = anf.agregar("a1", "u3");     // intento de darle 2 anfitriones a a1
    std::cout << "anf(a2) = " << anf.evaluar("a2") << "\n";
    std::cout << "Se pudo dar otro anfitrion a a1? " << (repetido ? "si" : "no") << "\n";
    std::cout << "anf es inyectiva?\n";
    bool anfInyectiva = anf.esInyectiva();
    std::cout << "   " << (anfInyectiva ? "si" : "no") << "\n";

    // SeHospedóCon ⊆ U × U  (huésped, anfitrión)
    Relacion seHospedoCon;
    seHospedoCon.agregar("u2", "u1");
    seHospedoCon.agregar("u4", "u3");
    std::cout << "SeHospedoCon irreflexiva? " << (seHospedoCon.esIrreflexiva() ? "si" : "no") << "\n";
    std::cout << "SeHospedoCon simetrica?   " << (seHospedoCon.esSimetrica() ? "si" : "no") << "\n";

    // R4 como inyectividad de l -> (anf, pre, des)
    Funcion llave;
    llave.agregar("a1", "u1|180000|Apartamento cerca al centro");
    llave.agregar("a2", "u1|260000|Cabana con vista");
    llave.agregar("a4", "u1|180000|Apartamento cerca al centro");   // duplicado de a1
    std::cout << "(anf, pre, des) es inyectiva? (R4)\n";
    bool llaveInyectiva = llave.esInyectiva();
    std::cout << "   " << (llaveInyectiva ? "si" : "no") << "\n";
    return 0;
}
