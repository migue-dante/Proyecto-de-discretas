// PlataformaBase.cpp: aquí van las búsquedas por id, los getters y los
// métodos que arman los conjuntos U, C, L y R con los ids.
#include "app/Plataforma.h"

// Pertenencia a U: devuelve true si hay un usuario con ese id.
bool Plataforma::existeUsuario(const std::string& id) const {
    return buscarUsuario(id) != nullptr;
}

// Pertenencia a C: devuelve true si hay una categoría con ese id.
bool Plataforma::existeCategoria(const std::string& id) const {
    return buscarCategoria(id) != nullptr;
}

// Pertenencia a L: devuelve true si hay un alojamiento con ese id.
bool Plataforma::existeAlojamiento(const std::string& id) const {
    return buscarAlojamiento(id) != nullptr;
}

// Pertenencia a R: devuelve true si hay una reserva con ese id.
bool Plataforma::existeReserva(const std::string& id) const {
    return buscarReserva(id) != nullptr;
}

// Recorremos los usuarios uno por uno hasta dar con el id. Con pocos datos
// esto alcanza de sobra. Devuelve un puntero al usuario o nullptr si no está.
const Usuario* Plataforma::buscarUsuario(const std::string& id) const {
    for (const Usuario& u : usuarios) {
        if (u.getId() == id) return &u;
    }
    return nullptr;
}

// Igual que buscarUsuario, pero en las categorías.
const Categoria* Plataforma::buscarCategoria(const std::string& id) const {
    for (const Categoria& c : categorias) {
        if (c.getId() == id) return &c;
    }
    return nullptr;
}

// Igual que buscarUsuario, pero en los alojamientos.
const Alojamiento* Plataforma::buscarAlojamiento(const std::string& id) const {
    for (const Alojamiento& l : alojamientos) {
        if (l.getId() == id) return &l;
    }
    return nullptr;
}

// Igual que buscarUsuario, pero en las reservas.
const Reserva* Plataforma::buscarReserva(const std::string& id) const {
    for (const Reserva& r : reservas) {
        if (r.getId() == id) return &r;
    }
    return nullptr;
}

// Devuelve la lista de usuarios, solo para leer.
const std::vector<Usuario>& Plataforma::getUsuarios() const { return usuarios; }

// Devuelve la lista de categorías, solo para leer.
const std::vector<Categoria>& Plataforma::getCategorias() const { return categorias; }

// Devuelve la lista de alojamientos, solo para leer.
const std::vector<Alojamiento>& Plataforma::getAlojamientos() const { return alojamientos; }

// Devuelve la lista de reservas, solo para leer.
const std::vector<Reserva>& Plataforma::getReservas() const { return reservas; }

// Arma U por extensión: metemos el id de cada usuario en un Conjunto.
Conjunto Plataforma::conjuntoUsuarios() const {
    Conjunto U;
    for (const Usuario& u : usuarios) U.agregar(u.getId());
    return U;
}

// Arma C con los ids de las categorías.
Conjunto Plataforma::conjuntoCategorias() const {
    Conjunto C;
    for (const Categoria& c : categorias) C.agregar(c.getId());
    return C;
}

// Arma L con los ids de los alojamientos.
Conjunto Plataforma::conjuntoAlojamientos() const {
    Conjunto L;
    for (const Alojamiento& l : alojamientos) L.agregar(l.getId());
    return L;
}

// Arma R con los ids de las reservas.
Conjunto Plataforma::conjuntoReservas() const {
    Conjunto R;
    for (const Reserva& r : reservas) R.agregar(r.getId());
    return R;
}
