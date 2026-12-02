// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaBase.cpp: búsquedas, getters y conjuntos U, C, L, R.
// Responsable: Miguel (base).
#include "app/Plataforma.h"

// ¿Existe un usuario con ese id? Recibe: id. Devuelve: true si id ∈ U.
bool Plataforma::existeUsuario(const std::string& id) const {
    return buscarUsuario(id) != nullptr;
}

// ¿Existe una categoría con ese id? Recibe: id. Devuelve: true si id ∈ C.
bool Plataforma::existeCategoria(const std::string& id) const {
    return buscarCategoria(id) != nullptr;
}

// ¿Existe un alojamiento con ese id? Recibe: id. Devuelve: true si id ∈ L.
bool Plataforma::existeAlojamiento(const std::string& id) const {
    return buscarAlojamiento(id) != nullptr;
}

// ¿Existe una reserva con ese id? Recibe: id. Devuelve: true si id ∈ R.
bool Plataforma::existeReserva(const std::string& id) const {
    return buscarReserva(id) != nullptr;
}

// Recorre U buscando el id (búsqueda lineal). Recibe: id.
// Devuelve: puntero al usuario o nullptr.
const Usuario* Plataforma::buscarUsuario(const std::string& id) const {
    for (const Usuario& u : usuarios) {
        if (u.getId() == id) return &u;
    }
    return nullptr;
}

// Recorre C buscando el id. Recibe: id. Devuelve: puntero o nullptr.
const Categoria* Plataforma::buscarCategoria(const std::string& id) const {
    for (const Categoria& c : categorias) {
        if (c.getId() == id) return &c;
    }
    return nullptr;
}

// Recorre L buscando el id. Recibe: id. Devuelve: puntero o nullptr.
const Alojamiento* Plataforma::buscarAlojamiento(const std::string& id) const {
    for (const Alojamiento& l : alojamientos) {
        if (l.getId() == id) return &l;
    }
    return nullptr;
}

// Recorre R buscando el id. Recibe: id. Devuelve: puntero o nullptr.
const Reserva* Plataforma::buscarReserva(const std::string& id) const {
    for (const Reserva& r : reservas) {
        if (r.getId() == id) return &r;
    }
    return nullptr;
}

// Devuelve: la lista de usuarios (solo lectura).
const std::vector<Usuario>& Plataforma::getUsuarios() const { return usuarios; }

// Devuelve: la lista de categorías (solo lectura).
const std::vector<Categoria>& Plataforma::getCategorias() const { return categorias; }

// Devuelve: la lista de alojamientos (solo lectura).
const std::vector<Alojamiento>& Plataforma::getAlojamientos() const { return alojamientos; }

// Devuelve: la lista de reservas (solo lectura).
const std::vector<Reserva>& Plataforma::getReservas() const { return reservas; }

// Construye U por extensión con los ids de los usuarios. Devuelve: el conjunto U.
Conjunto Plataforma::conjuntoUsuarios() const {
    Conjunto U;
    for (const Usuario& u : usuarios) U.agregar(u.getId());
    return U;
}

// Construye C con los ids de las categorías. Devuelve: el conjunto C.
Conjunto Plataforma::conjuntoCategorias() const {
    Conjunto C;
    for (const Categoria& c : categorias) C.agregar(c.getId());
    return C;
}

// Construye L con los ids de los alojamientos. Devuelve: el conjunto L.
Conjunto Plataforma::conjuntoAlojamientos() const {
    Conjunto L;
    for (const Alojamiento& l : alojamientos) L.agregar(l.getId());
    return L;
}

// Construye R con los ids de las reservas. Devuelve: el conjunto R.
Conjunto Plataforma::conjuntoReservas() const {
    Conjunto R;
    for (const Reserva& r : reservas) R.agregar(r.getId());
    return R;
}
