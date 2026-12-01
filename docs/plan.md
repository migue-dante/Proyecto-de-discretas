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
| 1 | Conjuntos y sus elementos | 0.5 | Integrante 1 |
| 2 | Propiedades de los conjuntos | 0.5 | Integrante 1 |
| 3 | Relaciones y funciones | 0.5 | Integrante 2 |
| 4 | Propiedades con fórmulas lógicas | 0.7 | Integrante 3 |
| 5 | Reglas de integridad | 0.7 | Integrante 3 |
| 6 | Ejemplo con datos y conflictos evitados | 0.6 | Integrante 4 |
| 7 | Redacción, notación, PDF y conclusiones | 0.5 | Integrante 2 arma; los cuatro escriben |
| 8 | Simulación | 1.0 | Los cuatro |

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
| `src/app/` | Resultado, Plataforma (`Plataforma.cpp` y `PlataformaReglas.cpp`), DatosEjemplo, Menu | a |
| `src/discretas/` | Conjunto, Relacion, Funcion | b |
| `src/main.cpp` | Crea el Menu y lo ejecuta | a |

## 6. Reparto (4 integrantes)

> El enunciado dice "máximo tres estudiantes": confirmen con el profesor que acepta 4.

| | Integrante 1: Conjuntos y menú | Integrante 2: Relaciones, funciones y PDF | Integrante 3: Lógica y reglas | Integrante 4: Dominio y datos |
|---|---|---|---|---|
| Informe | Criterios 1 y 2 | Criterio 3 y criterio 7 (glosario y PDF en LaTeX) | Criterios 4 y 5 | Criterio 6 |
| Código | `Conjunto` (b), `Menu` y `main` (a) | `Relacion`, `Funcion` y vistas matemáticas (b) | `Resultado` y `PlataformaReglas.cpp` (a) | `src/dominio/`, `Plataforma.cpp`, `DatosEjemplo` (a) |
| Puntos del informe | 1.0 | 1.0 | 1.4 | 0.6 + más código |
| Repasar | Conjuntos y operaciones; clases, `const`, referencias; `std::cin`/`std::getline` | Relaciones y propiedades, funciones; `std::pair`, herencia; LaTeX | Predicados, cuantificadores, negación, implicación, composición e inyectividad; métodos en varios `.cpp` | Producto cartesiano y tuplas; herencia simple, constructores, `enum class`, composición |
| Material | *Clase Conjuntos*, *conjunto clase 15 octubre*, `.py` de conjuntos | *Relaciones1/2*, *Funciones_1*, *Función piso, techo y compuesta* | *Clase1*, *Clase2*, notebook *logica_predicados_tarde* | Tablas 1 y 2 del anexo |

Antes de programar, los cuatro acuerdan los `.h` (nombres y firmas).
Cada uno debe poder explicar las partes de los otros tres.

| Integrante | Nombre |
|---|---|
| 1 | |
| 2 | |
| 3 | |
| 4 | |

## 7. Cronograma

| Fechas | Qué |
|---|---|
| 1–2 dic | Reunión de los cuatro: glosario, reparto y `.h`. Pedir al profe por escrito: permiso de IA, número de grupo y grupo de 4 |
| 2–4 dic | Informe en borrador (secciones 1–5 y tablas). `Conjunto`, `Relacion`, `Funcion`, dominio, Plataforma y R1…R5 |
| 4–5 dic | `Menu`, `main`, `DatosEjemplo`. Unir ramas a `main` |
| **5 dic** | **Hito: nivel (a) corre el escenario y el informe está completo en borrador** |
| 6–7 dic | Nivel (b). Si no va bien el 7, se queda en (a) |
| 8–9 dic | Conclusiones, PDF, prueba cruzada y ensayo de la sustentación |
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
