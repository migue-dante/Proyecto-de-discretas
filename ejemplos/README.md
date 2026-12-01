# Ejemplos ilustrativos

Tres programas cortos para que el equipo vea **cómo** se implementaría el plan.
**No son la entrega**: el código final va en `src/` y lo escribe y sustenta el equipo.
Cada archivo es independiente y compila solo (no entra en la tarea Ctrl+Shift+B).

| Archivo | Qué muestra | Tema / integrante |
|---|---|---|
| `01_conjuntos.cpp` | Conjunto a mano: pertenencia, unión, intersección, ⊆ como un ∀ | Conjuntos · integrante 1 |
| `02_relaciones_funciones.cpp` | Relacion, Funcion que hereda de Relacion, esFuncion, irreflexiva, inyectiva (R4) | Relaciones y funciones · integrante 1 |
| `03_plataforma_reglas.cpp` | Nivel (a): Plataforma con R1, R3 y R4 como métodos; aplicar, verificar y deshacer | Lógica y reglas · integrantes 2 y 3 |

```bash
g++ -std=c++17 -Wall ejemplos/01_conjuntos.cpp -o ej1 && ./ej1
g++ -std=c++17 -Wall ejemplos/02_relaciones_funciones.cpp -o ej2 && ./ej2
g++ -std=c++17 -Wall ejemplos/03_plataforma_reglas.cpp -o ej3 && ./ej3
```

Simplificaciones respecto al plan (para que quepan en un archivo): `struct` en vez de
las clases del dominio con `Entidad`, usuarios como solo ids, y faltan R2, R5,
categorías y estados de reserva.
