# Plan del proyecto final (modelo de Airbnb)

## 1. La idea en una frase

Primero se **modela** el sistema con matemáticas (conjuntos, relaciones,
funciones y lógica) y después se **programa** ese mismo modelo. El programa
no es un proyecto aparte: cada regla del código debe ser una fórmula del
informe. Así el informe y la simulación se defienden juntos en la sustentación.

```
Modelo matemático (informe)  ──►  Datos de ejemplo  ──►  Simulación (código)
   conjuntos, funciones,             6 huéspedes,           cada fórmula se
   fórmulas, reglas                  3 anfitriones, ...     vuelve una validación
```

## 2. Cómo se ve el modelo (borrador para discutir)

**Conjuntos:** U (usuarios), H (anfitriones), A (alojamientos), C (categorías),
R (reservas), E = {pendiente, completada, cancelada} (estados).

- H ⊆ U, definido por comprensión: H = { u ∈ U | ∃a ∈ A, anfitrion(a) = u }.
- Huéspedes: los usuarios que aparecen en alguna reserva.

**Funciones** (para cada una hay que decir dominio, codominio y si es
inyectiva, sobreyectiva o biyectiva):

- anfitrion: A → H (cada alojamiento tiene exactamente un anfitrión).
- categoria: A → C (exactamente una categoría).
- precio: A → ℝ⁺.
- huesped: R → U, alojamiento: R → A, estado: R → E.

**Relaciones:**

- Publica ⊆ H × A, Reserva ⊆ U × A. Se analiza qué propiedades tienen
  (reflexiva, simétrica, transitiva…) y se representan con matriz o grafo.
- "Mismo anfitrión" sobre A es una **relación de equivalencia**; sus clases
  agrupan los alojamientos de cada anfitrión. Lo mismo con "misma categoría".
  Esto conecta directo con *Relaciones2.pdf*.

**Fórmulas en lógica de primer orden** (ejemplos):

- Todo alojamiento tiene un anfitrión registrado: ∀a ∈ A ∃h ∈ H (anfitrion(a) = h).
- Nadie reserva su propio alojamiento: ∀r ∈ R (huesped(r) ≠ anfitrion(alojamiento(r))).
- Sus negaciones, para describir los casos rechazados.

**Reglas de integridad** (ejemplos):

- No hay dos alojamientos del mismo anfitrión con igual precio y descripción.
- Un alojamiento no tiene dos reservas activas en la misma fecha.
- Toda reserva apunta a un usuario y un alojamiento que existen.

## 3. Reparto entre 3 integrantes

| | A: Conjuntos y datos | B: Relaciones, funciones e integridad | C: Lógica y reservas |
|---|---|---|---|
| Informe | Conjuntos y elementos (0.5), propiedades (0.5), ejemplo con datos (0.6) | Relaciones y funciones (0.5), reglas de integridad (0.7) | Fórmulas lógicas (0.7), conclusiones |
| Simulación | Entidades y carga de datos | Validaciones de publicación | Reservas, estados y menú |
| Repasar | Conjuntos, comprensión/extensión, subconjuntos, operaciones, producto cartesiano | Relaciones y propiedades, matrices, equivalencia, funciones e inyectividad | Lógica proposicional y de predicados, cuantificadores, negación, equivalencias |
| Material | *Clase Conjuntos.pdf*, *conjunto clase 15 octubre.pdf*, los `.py` de conjuntos, Rosen (conjuntos) | *Relaciones1/2.pdf*, *Funciones_1*, *Función piso, techo y compuesta*, Rosen (relaciones y funciones) | *Clase1.pdf* (proposicional), *Clase2.pdf* (predicados), *Prenexa, Skolem.pdf*, notebook de predicados, Rosen (lógica) |

Todos: redacción y notación (0.5), revisar el trabajo de los otros y
preparar la sustentación. **Cada uno debe poder explicar las partes de los
demás**, porque el profesor puede preguntarle a cualquiera.

## 4. Fases

| Fase | Tiempo aprox. | Qué se hace | Entregable |
|---|---|---|---|
| 0. Arranque | 1–2 días | Acordar reparto, ponerse de acuerdo en la notación (nombres de conjuntos y funciones), confirmar con el profe fecha de entrega y si se pueden usar `set`/`map` | Tabla de responsables llena |
| 1. Modelo | ~1 semana | Cada uno escribe su sección del informe en borrador. Reunión al final para revisar que todo use la misma notación | Borrador del informe (secciones 1–5) |
| 2. Datos | 2–3 días | A arma las tablas (6 huéspedes, 3 anfitriones, 4 alojamientos, reservas buenas, rechazadas y conflictos). B y C revisan que cada rechazo viole una regla escrita | Tablas del ejemplo + archivo en `datos/` |
| 3. Simulación | ~1 semana | Programar las entidades, luego las reglas, luego el menú. Cada regla del informe se vuelve una validación | Programa que corre los casos del ejemplo |
| 4. Cierre | 2–3 días | Conclusiones, unir el informe, exportar a PDF, probar todo, ensayar la sustentación | PDF + código en el campus |

Orden importante: **el modelo va antes del código.** Si el código se escribe
primero, después cuesta justificar en el informe por qué funciona así.

## 5. Buenas prácticas

- **Notación única:** un apartado al inicio del informe con todos los símbolos.
  Lo hace A en la fase 0 y nadie inventa nombres nuevos sin avisar.
- **Trazabilidad:** en el informe, numerar las reglas (R1, R2…) y en el código
  poner el mismo número en el comentario de la función que la valida.
- **Git:** una rama por tarea, PR a `main` y otro integrante revisa (ver README).
- **Ejemplos que fallan:** cada regla debe tener al menos un caso del ejemplo
  que la viola y el programa lo rechaza. Eso es lo que más se luce al sustentar.
- **IA:** se permite como apoyo, pero solo se entrega lo que el equipo entienda
  y pueda explicar.

## 6. Sobre el lenguaje

El enunciado acepta "Python o su lenguaje de preferencia" y los ejemplos del
profe están en Python. C++ está bien y ya lo tienen configurado; solo tengan en
cuenta que en Python los conjuntos y diccionarios son más directos
(`set`, `dict`), y en C++ hay que usar `std::set` y `std::map` o hacerlos a mano.
