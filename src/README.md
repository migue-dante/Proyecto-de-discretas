# Código de la simulación (C++)

Esta carpeta está vacía por ahora: el código se escribirá más adelante.
Se puede usar IA como apoyo, pero todo el equipo debe poder **sustentar y
explicar** cada parte del código ante el profesor.

Organización sugerida:

| Carpeta / archivo | Qué va ahí | Tema del curso |
|---|---|---|
| `entidades/` | Usuarios, categorías, alojamientos y reservas (sus datos y cómo se guardan los conjuntos) | Conjuntos |
| `reglas/` | Las validaciones: no reservar el propio alojamiento, no publicar duplicados, todo alojamiento con anfitrión, una sola categoría, etc. Cada regla como una función que devuelve `true`/`false` | Predicados, relaciones, funciones |
| `main.cpp` | Menú para interactuar con el sistema (registrar, publicar, reservar, listar) | — |

Recuerden:

- Encabezado con integrantes, docente, número de grupo y "Proyecto Final" en **todos** los archivos (formato en el README principal).
- Comentarios en **cada función**.
- No usar librerías que resuelvan el ejercicio completo (confirmen con el profesor si se pueden usar `std::set`, `std::map` y `std::vector`).
