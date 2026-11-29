# Propuesta de reparto (3 integrantes)

> Propuesta para discutir. Cuando la acuerden, escriban los nombres en la tabla final.

El enunciado pide un **informe** (4.0 puntos) y una **simulación** (1.0 punto).
Cada persona toma una parte del informe **y** la parte del programa que
corresponde a lo que modeló, así el código y la teoría quedan coherentes.

| | Persona A: Conjuntos y datos | Persona B: Relaciones, funciones e integridad | Persona C: Lógica y reservas |
|---|---|---|---|
| **Informe** | Conjuntos y elementos (0.5) · Propiedades de los conjuntos (0.5) · Ejemplo con datos (0.6) | Relaciones y funciones (0.5) · Reglas de integridad (0.7) | Propiedades en lógica de primer orden (0.7) · Conclusiones |
| **Programa** | `src/entidades/`: usuarios, categorías, alojamientos; cargar `datos/` | `src/reglas/`: alojamiento con un solo anfitrión y una sola categoría, publicación duplicada | `src/reglas/` y `main.cpp`: crear reservas, estados (pendiente, completada, cancelada), rechazar reservar el propio alojamiento |
| **Puntos del informe** | 1.6 | 1.2 | 0.7 + conclusiones |

Entre los tres: redacción y notación (0.5), revisión cruzada de los PR y prueba final del menú.
C tiene menos puntos del informe porque arma el menú y une el programa.

## Dependencias y orden

1. **A** define primero cómo se representan los conjuntos y entidades (IDs, atributos) y los sube a `main`, aunque sea básico. Los demás lo usan.
2. **B** y **C** escriben sus reglas sobre esas entidades. Las fórmulas de C (informe) y las validaciones de B y C (código) deben decir lo mismo.
3. **A** prepara los datos del ejemplo (6 huéspedes, 3 anfitriones, 4 alojamientos, reservas válidas, rechazadas y conflictos). Sirven para el informe y para probar el programa.
4. Al final: unir el informe, exportar a PDF y probar el programa completo con los datos.

## Responsables

| Parte | Responsable |
|---|---|
| A: Conjuntos y datos | |
| B: Relaciones, funciones e integridad | |
| C: Lógica y reservas | |
