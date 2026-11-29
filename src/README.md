# Código de la simulación (C++)

Esta carpeta está vacía a propósito: **el código lo escribe el equipo**.
El enunciado prohíbe copiar código de Internet, de IA o de compañeros.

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
