# Código de la simulación (C++)

Esta carpeta está vacía por ahora: el código se escribirá más adelante.
Se puede usar IA como apoyo, pero todo el equipo debe poder **sustentar y
explicar** cada parte del código ante el profesor.

Organización (ver `docs/plan.md`):

| Carpeta / archivo | Qué va ahí | Nivel |
|---|---|---|
| `dominio/` | Entidad, Usuario, Categoria, Alojamiento, Reserva, EstadoReserva | a |
| `app/` | Resultado, Plataforma (`PlataformaBase.cpp` Miguel, `PlataformaOperaciones.cpp` y `PlataformaReglas.cpp` integrante 3, `PlataformaVistas.cpp` integrante 2), DatosEjemplo, Menu | a |
| `discretas/` | Conjunto, Relacion, Funcion, escritas a mano | b |
| `main.cpp` | Crea el Menu y lo ejecuta | a |

Recuerden:

- Encabezado con integrantes, docente, número de grupo y "Proyecto Final" en **todos** los archivos (formato en el README principal).
- Comentarios en **cada función**.
- Sin `using namespace std`, sin `new` ni `delete`.
- Operaciones de conjuntos a mano: `std::vector`/`std::set` solo para guardar datos.
