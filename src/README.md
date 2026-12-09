# Código de la simulación (C++)

| Carpeta / archivo | Qué hay | Nivel |
|---|---|---|
| `dominio/` | Entidad, Usuario, Categoria, Alojamiento, Reserva, EstadoReserva | a |
| `app/` | Resultado, Plataforma (`PlataformaBase.cpp`: búsquedas y conjuntos; `PlataformaOperaciones.cpp`: registrar, publicar, reservar, cambiar estado; `PlataformaReglas.cpp`: R1–R6; `PlataformaVistas.cpp`: A, H, funciones y relaciones), DatosEjemplo, Menu | a |
| `discretas/` | Conjunto, Relacion, Funcion, escritas a mano | b |
| `main.cpp` | Crea la plataforma, carga los datos y abre el menú | a |

Reglas del código:

- Comentarios en **cada función**: qué hace, qué recibe y qué devuelve.
- Sin `using namespace std`, sin `new` ni `delete`.
- Operaciones de conjuntos a mano: `std::vector` solo para guardar datos.
