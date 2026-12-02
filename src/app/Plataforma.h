// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Plataforma: el "universo" del modelo. Guarda los conjuntos U, C, L y R,
// ofrece las operaciones (registrar, publicar, reservar...) y verifica que
// después de cada cambio se cumplan las reglas R1–R5 (invariantes).
//
// La implementación está repartida en varios .cpp para que no haya choques en Git:
//   PlataformaBase.cpp        -> Miguel        (búsquedas, getters, conjuntos U, L, C)
//   PlataformaOperaciones.cpp -> integrante 3  (registrar, publicar, reservar, cambiarEstado)
//   PlataformaReglas.cpp      -> integrante 3  (R1–R5)
//   PlataformaVistas.cpp      -> integrante 2  (A, H, funciones y relaciones del modelo)
#pragma once

#include <string>
#include <vector>
#include "app/Resultado.h"
#include "discretas/Conjunto.h"
#include "discretas/Funcion.h"
#include "discretas/Relacion.h"
#include "dominio/Alojamiento.h"
#include "dominio/Categoria.h"
#include "dominio/EstadoReserva.h"
#include "dominio/Reserva.h"
#include "dominio/Usuario.h"

class Plataforma {
private:
    std::vector<Usuario> usuarios;          // U
    std::vector<Categoria> categorias;      // C
    std::vector<Alojamiento> alojamientos;  // L
    std::vector<Reserva> reservas;          // R

public:
    // ---------- Operaciones (PlataformaOperaciones.cpp, integrante 3) ----------
    // Patrón de todas: aplicar el cambio, verificarReglas() y, si alguna regla
    // falla, deshacer (pop_back) y devolver el error con el contraejemplo.

    // Agrega un usuario a U. Recibe: id, nombre, correo, ubicación.
    Resultado registrarUsuario(const std::string& id, const std::string& nombre,
                               const std::string& correo, const std::string& ubicacion);

    // Agrega una categoría a C. Recibe: id y nombre.
    Resultado crearCategoria(const std::string& id, const std::string& nombre);

    // Agrega un alojamiento a L. Recibe: id, anfitrión, categoría, precio, descripción.
    Resultado publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                  const std::string& idCategoria, int precio,
                                  const std::string& descripcion);

    // Agrega una reserva a R (el anfitrión se toma del alojamiento).
    // Recibe: id, huésped, alojamiento y fecha "AAAA-MM-DD".
    Resultado reservar(const std::string& id, const std::string& idHuesped,
                       const std::string& idAlojamiento, const std::string& fecha);

    // Cambia est(r). Recibe: id de la reserva y el nuevo estado.
    Resultado cambiarEstado(const std::string& idReserva, EstadoReserva nuevo);

    // ---------- Reglas R1–R5 (PlataformaReglas.cpp, integrante 3) ----------
    // Cada una devuelve ok o error con el contraejemplo que la viola.

    Resultado verificarAnfitrionRegistrado() const; // R1: ∀l ∈ L: anf(l) ∈ U
    Resultado verificarCategoriaUnica() const;      // R2: ∀l ∈ L: cat(l) ∈ C
    Resultado verificarNoAutoReserva() const;       // R3: ∀r ∈ R: hue(r) ≠ ane(r)
    Resultado verificarSinDuplicados() const;       // R4: (anf, pre, des) inyectiva
    Resultado verificarCoherenciaReserva() const;   // R5: ∀r ∈ R: ane(r) = anf(alo(r))

    // Conjunción R1 ∧ R2 ∧ R3 ∧ R4 ∧ R5. Devuelve: el primer error, u ok.
    Resultado verificarReglas() const;

    // ---------- Búsquedas y acceso (PlataformaBase.cpp, Miguel) ----------

    bool existeUsuario(const std::string& id) const;     // ¿id ∈ U?
    bool existeCategoria(const std::string& id) const;   // ¿id ∈ C?
    bool existeAlojamiento(const std::string& id) const; // ¿id ∈ L?
    bool existeReserva(const std::string& id) const;     // ¿id ∈ R?

    // Buscan por id. Devuelven: puntero al elemento, o nullptr si no existe.
    // (El puntero es solo para leer en el momento; no se guarda.)
    const Usuario* buscarUsuario(const std::string& id) const;
    const Categoria* buscarCategoria(const std::string& id) const;
    const Alojamiento* buscarAlojamiento(const std::string& id) const;
    const Reserva* buscarReserva(const std::string& id) const;

    // Listas completas (solo lectura), para el menú y los reportes.
    const std::vector<Usuario>& getUsuarios() const;
    const std::vector<Categoria>& getCategorias() const;
    const std::vector<Alojamiento>& getAlojamientos() const;
    const std::vector<Reserva>& getReservas() const;

    // ---------- Vistas como conjuntos (PlataformaBase.cpp, Miguel) ----------
    Conjunto conjuntoUsuarios() const;      // U
    Conjunto conjuntoCategorias() const;    // C
    Conjunto conjuntoAlojamientos() const;  // L
    Conjunto conjuntoReservas() const;      // R

    // ---------- Vistas matemáticas (PlataformaVistas.cpp, integrante 2) ----------
    Conjunto anfitriones() const;  // A = {u ∈ U | ∃l ∈ L: anf(l) = u}
    Conjunto huespedes() const;    // H = {u ∈ U | ∃r ∈ R: hue(r) = u}

    Funcion funcionAnfitrion() const;         // anf: L → U
    Funcion funcionCategoria() const;         // cat: L → C
    Funcion funcionHuesped() const;           // hue: R → U
    Funcion funcionAlojamiento() const;       // alo: R → L
    Funcion funcionAnfitrionReserva() const;  // ane: R → U

    Relacion relacionPublica() const;         // Publica ⊆ U × L
    Relacion relacionSeHospedoCon() const;    // SeHospedóCon ⊆ U × U
};
