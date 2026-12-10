// PlataformaOperaciones.cpp: registrar, crear categoría, publicar, reservar y
// cambiar estado.
// Para no tener que pensar cada regla en cada operación, elegimos un mismo
// esquema para todas las que agregan algo: primero metemos el elemento, luego
// revisamos R1 a R6 y, si alguna falla, lo sacamos con pop_back. Como el último
// en entrar es el que acabamos de meter, pop_back deja todo como estaba. Así
// las reglas se cumplen antes y después de cada operación.
// Antes de meter nada revisamos los datos de entrada (prefijo del id, correo y
// fecha), para que nunca entre a los conjuntos algo mal escrito.
#include "app/Plataforma.h"

// Revisa que el id empiece por la letra de su conjunto (u, c, l o r) y tenga
// algo después. Lo pedimos para que U, C, L y R nunca compartan elementos, o
// sea, para que sean disjuntos. Devuelve true si el id está bien.
static bool tienePrefijo(const std::string& id, char letra) {
    return id.size() >= 2 && id[0] == letra;
}

// Revisión sencilla del correo: que tenga una '@' que no esté ni al principio
// ni al final. No quisimos complicarnos más que eso. Devuelve true si pasa.
static bool esCorreoValido(const std::string& correo) {
    std::string::size_type arroba = correo.find('@');
    return arroba != std::string::npos && arroba > 0 && arroba + 1 < correo.size();
}

// Año bisiesto: divisible por 4 y no por 100, o divisible por 400.
// Devuelve true si ese año febrero tiene 29 días.
static bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

// Revisa que el texto sea una fecha real escrita "AAAA-MM-DD", es decir, un
// elemento de F. Primero el formato (10 caracteres, guiones en las posiciones
// 4 y 7 y dígitos en lo demás), después que el mes vaya de 1 a 12 y que el día
// exista en ese mes, contando los bisiestos. Devuelve true si es válida.
static bool esFechaValida(const std::string& f) {
    if (f.size() != 10 || f[4] != '-' || f[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (f[i] < '0' || f[i] > '9') return false;
    }
    int anio = std::stoi(f.substr(0, 4));
    int mes = std::stoi(f.substr(5, 2));
    int dia = std::stoi(f.substr(8, 2));
    if (mes < 1 || mes > 12) return false;
    const int diasDelMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximo = diasDelMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) maximo = 29;
    return dia >= 1 && dia <= maximo;
}

// Agrega un usuario a U con su id, nombre, correo y ubicación.
// Lo rechazamos si el id no empieza por 'u', si el id ya existe (dos usuarios
// no pueden tener el mismo id), si el correo no es válido o si ya lo usa otro.
// Devuelve ok o el error que corresponda.
Resultado Plataforma::registrarUsuario(const std::string& id, const std::string& nombre,
                                       const std::string& correo, const std::string& ubicacion) {
    if (!tienePrefijo(id, 'u'))
        return Resultado::error("El id de un usuario debe empezar por 'u' (U, C, L y R son disjuntos).");
    if (existeUsuario(id)) return Resultado::error("El usuario " + id + " ya existe.");
    if (!esCorreoValido(correo))
        return Resultado::error("El correo " + correo + " no es válido (debe tener la forma nombre@dominio).");
    for (const Usuario& u : usuarios) {
        if (u.getCorreo() == correo)
            return Resultado::error("El correo " + correo + " ya lo usa " + u.getId() +
                                    " (dos usuarios no comparten correo).");
    }
    usuarios.push_back(Usuario(id, nombre, correo, ubicacion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        usuarios.pop_back();
        return r;
    }
    return Resultado::ok("Usuario " + id + " (" + nombre + ") registrado.");
}

// Agrega una categoría a C con su id y nombre. La rechazamos si el id no
// empieza por 'c' o si ya existe. Devuelve ok o el error.
Resultado Plataforma::crearCategoria(const std::string& id, const std::string& nombre) {
    if (!tienePrefijo(id, 'c'))
        return Resultado::error("El id de una categoría debe empezar por 'c' (U, C, L y R son disjuntos).");
    if (existeCategoria(id)) return Resultado::error("La categoría " + id + " ya existe.");
    categorias.push_back(Categoria(id, nombre));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        categorias.pop_back();
        return r;
    }
    return Resultado::ok("Categoría " + id + " (" + nombre + ") creada.");
}

// Publica un alojamiento en L con su id, anfitrión, categoría, precio y
// descripción. Antes de meterlo revisamos el prefijo 'l', que el id no exista y
// que el precio sea positivo. Si después de meterlo falla R1, R2 o R4, lo
// sacamos. Devuelve ok o el error con la regla que falló.
Resultado Plataforma::publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                          const std::string& idCategoria, int precio,
                                          const std::string& descripcion) {
    if (!tienePrefijo(id, 'l'))
        return Resultado::error("El id de un alojamiento debe empezar por 'l' (U, C, L y R son disjuntos).");
    if (existeAlojamiento(id)) return Resultado::error("El alojamiento " + id + " ya existe.");
    if (precio <= 0) return Resultado::error("El precio debe ser positivo (pre: L -> N+).");
    alojamientos.push_back(Alojamiento(id, idAnfitrion, idCategoria, precio, descripcion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        alojamientos.pop_back();   // lo sacamos y queda todo como antes
        return r;
    }
    return Resultado::ok("Alojamiento " + id + " publicado por " + idAnfitrion + ".");
}

// Agrega una reserva a R con su id, huésped, alojamiento y fecha "AAAA-MM-DD".
// El anfitrión no se le pide al usuario: lo sacamos del alojamiento, o sea
// ane(r) = anf(alo(r)), y por eso R5 siempre se cumple.
// La rechazamos si el id no empieza por 'r', si el huésped o el alojamiento no
// existen, si la fecha no es válida, o si después de meterla falla R3 o R6.
Resultado Plataforma::reservar(const std::string& id, const std::string& idHuesped,
                               const std::string& idAlojamiento, const std::string& fecha) {
    if (!tienePrefijo(id, 'r'))
        return Resultado::error("El id de una reserva debe empezar por 'r' (U, C, L y R son disjuntos).");
    if (existeReserva(id)) return Resultado::error("La reserva " + id + " ya existe.");
    if (!existeUsuario(idHuesped))
        return Resultado::error("El huésped " + idHuesped + " no está registrado (hue: R -> U).");
    const Alojamiento* l = buscarAlojamiento(idAlojamiento);
    if (l == nullptr)
        return Resultado::error("No existe el alojamiento " + idAlojamiento + " (alo: R -> L).");
    if (!esFechaValida(fecha))
        return Resultado::error("La fecha " + fecha + " no es válida: usa AAAA-MM-DD (fec: R -> F).");
    reservas.push_back(Reserva(id, idHuesped, idAlojamiento, l->getIdAnfitrion(), fecha));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        reservas.pop_back();
        return r;
    }
    return Resultado::ok("Reserva " + id + ": " + idHuesped + " reserva " + idAlojamiento +
                         " el " + fecha + ".");
}

// Cambia el estado de una reserva. Decidimos que solo una reserva pendiente
// puede pasar a completada o cancelada; una vez completada o cancelada ya no
// cambia. Aquí no hace falta revisar R1 a R6, porque cambiar el estado no
// puede romper ninguna (una cancelada incluso libera el día para R6).
// Recibe el id de la reserva y el nuevo estado. Devuelve ok o el error.
Resultado Plataforma::cambiarEstado(const std::string& idReserva, EstadoReserva nuevo) {
    for (Reserva& r : reservas) {
        if (r.getId() == idReserva) {
            if (r.getEstado() != EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está " +
                                        estadoATexto(r.getEstado()) + " y no puede cambiar.");
            }
            if (nuevo == EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está pendiente.");
            }
            r.setEstado(nuevo);
            return Resultado::ok("Reserva " + idReserva + " ahora está " + estadoATexto(nuevo) + ".");
        }
    }
    return Resultado::error("No existe la reserva " + idReserva + ".");
}
