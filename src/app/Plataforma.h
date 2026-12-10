// Plataforma: es donde vive todo el modelo. Guarda los conjuntos U, C, L y R,
// tiene las operaciones (registrar, publicar, reservar, cambiar estado) y,
// después de cada cambio, revisa que se sigan cumpliendo las reglas R1 a R6.
//
// Como la clase salía muy larga, partimos su implementación en cuatro .cpp,
// uno por tema:
//   PlataformaBase.cpp        búsquedas, getters y los conjuntos U, C, L, R
//   PlataformaOperaciones.cpp registrar, crear, publicar, reservar, cambiarEstado
//   PlataformaReglas.cpp      las reglas R1 a R6
//   PlataformaVistas.cpp      A, H y las funciones y relaciones del modelo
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
    // Cada conjunto básico lo guardamos en un std::vector de objetos. El vector
    // solo es el lugar donde quedan guardados (el profe nos dejó usarlo para
    // eso). Que no haya ids repetidos no lo hace el vector: lo revisamos
    // nosotros antes de cada push_back, en PlataformaOperaciones.cpp.
    // Usamos vector y no arreglos fijos porque no sabemos cuántos elementos va
    // a crear el usuario desde el menú.
    std::vector<Usuario> usuarios;          // U
    std::vector<Categoria> categorias;      // C
    std::vector<Alojamiento> alojamientos;  // L
    std::vector<Reserva> reservas;          // R

public:
    // ---------- Operaciones (PlataformaOperaciones.cpp) ----------
    // Todas las que agregan algo siguen el mismo esquema que elegimos:
    // aplicamos el cambio, llamamos a verificarReglas() y, si alguna regla
    // falla, lo deshacemos con pop_back y devolvemos el error con el contraejemplo.

    // Agrega un usuario a U. Recibe id, nombre, correo y ubicación.
    Resultado registrarUsuario(const std::string& id, const std::string& nombre,
                               const std::string& correo, const std::string& ubicacion);

    // Agrega una categoría a C. Recibe id y nombre.
    Resultado crearCategoria(const std::string& id, const std::string& nombre);

    // Agrega un alojamiento a L. Recibe id, anfitrión, categoría, precio y descripción.
    Resultado publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                  const std::string& idCategoria, int precio,
                                  const std::string& descripcion);

    // Agrega una reserva a R. El anfitrión no se pide: lo sacamos del alojamiento.
    // Recibe id, huésped, alojamiento y fecha "AAAA-MM-DD".
    Resultado reservar(const std::string& id, const std::string& idHuesped,
                       const std::string& idAlojamiento, const std::string& fecha);

    // Cambia el estado de una reserva. Recibe el id de la reserva y el nuevo estado.
    Resultado cambiarEstado(const std::string& idReserva, EstadoReserva nuevo);

    // ---------- Reglas R1 a R6 (PlataformaReglas.cpp) ----------
    // Cada una devuelve ok, o un error que dice qué elemento rompe la regla.

    Resultado verificarAnfitrionRegistrado() const; // R1: ∀l ∈ L: anf(l) ∈ U
    Resultado verificarCategoriaUnica() const;      // R2: ∀l ∈ L: cat(l) ∈ C
    Resultado verificarNoAutoReserva() const;       // R3: ∀r ∈ R: hue(r) ≠ ane(r)
    Resultado verificarSinDuplicados() const;       // R4: (anf, pre, des) inyectiva
    Resultado verificarCoherenciaReserva() const;   // R5: ∀r ∈ R: ane(r) = anf(alo(r))
    Resultado verificarSinDobleReserva() const;     // R6: un alojamiento, una reserva activa por día

    // Revisa las seis reglas juntas (R1 ∧ R2 ∧ ... ∧ R6). Devuelve el primer
    // error que encuentre, u ok si se cumplen todas.
    Resultado verificarReglas() const;

    // ---------- Búsquedas y acceso (PlataformaBase.cpp) ----------

    bool existeUsuario(const std::string& id) const;     // ¿id ∈ U?
    bool existeCategoria(const std::string& id) const;   // ¿id ∈ C?
    bool existeAlojamiento(const std::string& id) const; // ¿id ∈ L?
    bool existeReserva(const std::string& id) const;     // ¿id ∈ R?

    // Buscan por id y devuelven un puntero al elemento, o nullptr si no existe.
    // El puntero lo usamos solo para leer en ese momento; nunca lo guardamos.
    const Usuario* buscarUsuario(const std::string& id) const;
    const Categoria* buscarCategoria(const std::string& id) const;
    const Alojamiento* buscarAlojamiento(const std::string& id) const;
    const Reserva* buscarReserva(const std::string& id) const;

    // Las listas completas, solo para leer, para que el menú las pueda mostrar.
    const std::vector<Usuario>& getUsuarios() const;
    const std::vector<Categoria>& getCategorias() const;
    const std::vector<Alojamiento>& getAlojamientos() const;
    const std::vector<Reserva>& getReservas() const;

    // ---------- Vistas como conjuntos (PlataformaBase.cpp) ----------
    Conjunto conjuntoUsuarios() const;      // U
    Conjunto conjuntoCategorias() const;    // C
    Conjunto conjuntoAlojamientos() const;  // L
    Conjunto conjuntoReservas() const;      // R

    // ---------- Vistas matemáticas (PlataformaVistas.cpp) ----------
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
