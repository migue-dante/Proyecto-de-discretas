# Plan del proyecto final (modelo de Airbnb)

> Resumen del plan del equipo. La versión completa, con analogías y todas las
> preguntas para la sustentación, está en el documento compartido del grupo.

## 1. La idea

El proyecto es sobre todo un **informe** (4.0 de 5.0) que modela Airbnb con
conjuntos, relaciones, funciones y lógica de primer orden. El **programa en
C++** (1.0) es la maqueta de ese informe: cada fórmula del informe se vuelve
una comprobación del código, con el mismo nombre y número.

Analogía: el informe es el plano de la casa y el programa es la maqueta. Primero
el plano, después la maqueta, y los dos usan los mismos nombres.

| # | Criterio | Pts | Quién |
|---|---|---|---|
| 1 | Conjuntos y sus elementos | 0.5 | Miguel |
| 2 | Propiedades de los conjuntos | 0.5 | Miguel |
| 3 | Relaciones y funciones | 0.5 | Integrante 2 |
| 4 | Propiedades con fórmulas lógicas | 0.7 | Integrante 3 |
| 5 | Reglas de integridad | 0.7 | Integrante 3 |
| 6 | Ejemplo con datos y conflictos evitados | 0.6 | Integrante 4 |
| 7 | Redacción, notación, PDF y conclusiones | 0.5 | Integrante 4 arma el PDF; integrante 2 cierra conclusiones |
| 8 | Simulación | 1.0 | Los cuatro; Miguel integra |

No entran: resolución, unificación, Skolem, prenexa, sucesiones, notación O ni demostraciones.

## 2. Reglas y decisiones

- Encabezado en todos los archivos (integrantes, docente, grupo, "Proyecto Final"), con `//`.
- Comentario en cada función: qué hace, qué recibe, qué devuelve.
- Sin `using namespace std`. Sin `new` ni `delete`.
- Operaciones de conjuntos **a mano**; `std::vector`/`std::set` solo para guardar datos.
- Propuesta **B por niveles**, solo (a) y (b). Las reglas son **métodos de Plataforma**.
- IA permitida de palabra si se sustenta: pedir el permiso por escrito.

## 3. Glosario

**Conjuntos:** U usuarios · L alojamientos · C categorías · R reservas ·
E = {pendiente, completada, cancelada} · F fechas.
A (anfitriones) = {u ∈ U | ∃l ∈ L: anf(l) = u} · H (huéspedes) = {u ∈ U | ∃r ∈ R: hue(r) = u}.
A y H se calculan, no se guardan.

**Funciones (todas totales):** anf: L → U · cat: L → C · pre: L → ℕ⁺ · des: L → textos ·
hue: R → U · alo: R → L · ane: R → U · est: R → E · id: U → identificadores (inyectiva).

**Relaciones:** Publica ⊆ U × L · Reservó ⊆ U × L · la reserva como tupla en
U × L × U × F × E · SeHospedóCon ⊆ U × U (irreflexiva por R3).

## 4. Reglas

| # | Regla | Fórmula | Método en Plataforma |
|---|---|---|---|
| R1 | Anfitrión registrado | ∀l ∈ L: anf(l) ∈ U | `verificarAnfitrionRegistrado()` |
| R2 | Categoría única | ∀l ∈ L: cat(l) ∈ C | `verificarCategoriaUnica()` |
| R3 | No auto-reserva | ∀r ∈ R: hue(r) ≠ ane(r) | `verificarNoAutoReserva()` |
| R4 | Sin duplicados | ∀l₁, l₂ ∈ L: (anf(l₁) = anf(l₂) ∧ pre(l₁) = pre(l₂) ∧ des(l₁) = des(l₂)) → l₁ = l₂ | `verificarSinDuplicados()` |
| R5 | Coherencia de la reserva | ∀r ∈ R: ane(r) = anf(alo(r)) | `verificarCoherenciaReserva()` |

R1 usa ∈ y no ∃ porque, si anf es función de L en U, "∃u: anf(l) = u" siempre es
verdadero. Lo que puede fallar es que el id del anfitrión no exista en U.
Un rechazo es la negación: ¬∀x P(x) ≡ ∃x ¬P(x), y el programa muestra ese contraejemplo.

## 5. Diseño del programa

- **Nivel (a), entregable por sí solo:** clases del dominio (`Entidad` base simple,
  `Usuario`, `Categoria`, `Alojamiento`, `Reserva`, `enum class EstadoReserva`),
  `Resultado`, `Plataforma` con las operaciones y R1…R5 escritas con `for`,
  `DatosEjemplo`, `Menu` (única clase que usa `std::cin`/`std::cout`) y `main`.
- **Nivel (b):** `Conjunto`, `Relacion` y `Funcion` (hereda de `Relacion`), más
  vistas matemáticas en Plataforma (`anfitriones()`, `funcionAnfitrion()`,
  `relacionSeHospedoCon()`…). Las reglas se reescriben con ellas.
- Cada operación aplica el cambio, verifica las reglas y lo deshace si alguna falla.

| Carpeta | Contenido | Nivel |
|---|---|---|
| `src/dominio/` | Entidad, Usuario, Categoria, Alojamiento, Reserva, EstadoReserva | a |
| `src/app/` | Resultado, Plataforma (`PlataformaBase.cpp`, `PlataformaOperaciones.cpp`, `PlataformaReglas.cpp`, `PlataformaVistas.cpp`), DatosEjemplo, Menu | a |
| `src/discretas/` | Conjunto, Relacion, Funcion | b |
| `src/main.cpp` | Crea el Menu y lo ejecuta | a |

## 6. Reparto (4 integrantes, autorizado por el profesor)

Miguel toma la **base y la integración**: escribe primero lo que todos usan
(glosario, `.h`, dominio, `Conjunto`) y al final une el trabajo de todos.
Analogía: es el arquitecto que hace el plano y los cimientos; los demás construyen
cada piso encima. Por eso su parte va primero.

| | Miguel (1): Base e integración | Integrante 2: Relaciones y funciones | Integrante 3: Lógica, reglas y operaciones | Integrante 4: Datos, menú y PDF |
|---|---|---|---|---|
| Informe | Glosario. Criterios 1 y 2 | Criterio 3. Redacción final de conclusiones | Criterios 4 y 5 | Criterio 6. Armado del PDF (criterio 7) |
| Código | Todos los `.h`, `src/dominio/`, `Resultado`, `Conjunto`, `main`. Une los PR | `Relacion`, `Funcion`, vistas matemáticas, R1/R4/R5 con ellas (nivel b) | `PlataformaReglas.cpp` (R1…R5) y `PlataformaOperaciones.cpp` (operaciones) | `DatosEjemplo` y `Menu` |
| Coordinación | Repo, ramas, reuniones, cronograma | | | |
| Repasar | Conjuntos; clases, `const`, referencias, herencia simple, `enum class`, `.h`/`.cpp`; Git | Relaciones y propiedades, funciones; `std::pair`, herencia | Predicados, cuantificadores, negación, composición, inyectividad; deshacer cambios | Producto cartesiano y tuplas; `std::cin`/`std::getline`; LaTeX |
| Material | *Clase Conjuntos*, *conjunto clase 15 octubre*, `.py` de conjuntos | *Relaciones1/2*, *Funciones_1*, *Función piso, techo y compuesta* | *Clase1*, *Clase2*, notebook *logica_predicados_tarde* | Tablas 1 y 2 del anexo, `ejemplo.tex` |

### Qué desbloquea a quién

| Quién necesita | Qué | De quién | Para cuándo |
|---|---|---|---|
| Todos | Glosario y `.h` de todas las clases | Miguel | 2 dic en la noche |
| Integrante 3 | Dominio y `Resultado` | Miguel | 2 dic en la noche |
| Integrante 4 | Firmas de las operaciones de Plataforma | Miguel | 2 dic en la noche |
| Integrante 2 | `Conjunto` funcionando | Miguel | 3 dic |
| Integrante 4 | Reglas y operaciones funcionando (para el menú) | Integrante 3 | 4 dic |
| Miguel | Pull requests de todos | 2, 3 y 4 | 5 dic |

Mientras Miguel arma la base (1–2 dic), los demás escriben su sección del informe, que no necesita código.

| Integrante | Nombre |
|---|---|
| 1 | Miguel |
| 2 | |
| 3 | |
| 4 | |

## 7. Cronograma

| Fechas | Qué |
|---|---|
| 1–2 dic | Miguel: glosario, `.h`, dominio y `Resultado` → base en `main` el 2 en la noche. Los demás: sus secciones del informe |
| 3–4 dic | `Conjunto`, `Relacion`, `Funcion`, R1…R5, operaciones, `DatosEjemplo`, `Menu`. Miguel revisa y une PR |
| **5 dic** | **Hito: Miguel integra; nivel (a) corre el escenario e informe en borrador completo** |
| 6–7 dic | Nivel (b). Si no va bien el 7, se queda en (a) |
| 8–9 dic | Conclusiones, PDF final, prueba cruzada y ensayo de la sustentación |
| **10 dic** | **Entrega en el campus** |

## 8. Escenario de prueba

| # | Operación | Resultado | Regla |
|---|---|---|---|
| 1 | u1 publica un apartamento (c1, 180.000) | Aceptada: a1 | — |
| 2 | u1 publica una cabaña (c2, 260.000) | Aceptada: a2 | — |
| 3 | u3 publica un apartamento (c1, 150.000) | Aceptada: a3 | — |
| 4 | u2 reserva a1 el 2026-03-14 | Aceptada: r1 | — |
| 5 | u1 intenta reservar su cabaña a2 | Rechazada | R3 |
| 6 | u1 publica de nuevo a1 (igual precio y descripción) | Rechazada | R4 |
| 7 | u9 (no registrado) intenta publicar | Rechazada | R1 |
| 8 | u4 reserva a3 el 2026-03-20 | Aceptada: r2 | — |
| 9 | r1 pasa a completada | Aceptada | — |

Falta un caso para R2 (categoría c9 inexistente). El ejemplo del informe debe
tener al menos 6 huéspedes, 3 anfitriones y 4 alojamientos.
