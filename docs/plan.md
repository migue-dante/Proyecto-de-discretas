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

| # | Criterio | Pts |
|---|---|---|
| 1 | Conjuntos y sus elementos | 0.5 |
| 2 | Propiedades de los conjuntos | 0.5 |
| 3 | Relaciones y funciones | 0.5 |
| 4 | Propiedades con fórmulas lógicas | 0.7 |
| 5 | Reglas de integridad | 0.7 |
| 6 | Ejemplo con datos y conflictos evitados | 0.6 |
| 7 | Redacción, notación, PDF y conclusiones | 0.5 |
| 8 | Simulación | 1.0 |

No entran: resolución, unificación, Skolem, prenexa, sucesiones, notación O ni demostraciones.

## 2. Reglas y decisiones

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
| R6 | Sin doble reserva | ∀r₁, r₂ ∈ R: (alo(r₁) = alo(r₂) ∧ fec(r₁) = fec(r₂) ∧ est(r₁) ≠ cancelada ∧ est(r₂) ≠ cancelada) → r₁ = r₂ | `verificarSinDobleReserva()` |

R1 usa ∈ y no ∃ porque, si anf es función de L en U, "∃u: anf(l) = u" siempre es
verdadero. Lo que puede fallar es que el id del anfitrión no exista en U.
Un rechazo es la negación: ¬∀x P(x) ≡ ∃x ¬P(x), y el programa muestra ese contraejemplo.

## 5. Diseño del programa

- **Nivel (a), entregable por sí solo:** clases del dominio (`Entidad` base simple,
  `Usuario`, `Categoria`, `Alojamiento`, `Reserva`, `enum class EstadoReserva`),
  `Resultado`, `Plataforma` con las operaciones y R1…R6 escritas con `for`,
  `DatosEjemplo`, `Menu` (única clase que usa `std::cin`/`std::cout`) y `main`.
- **Nivel (b):** `Conjunto`, `Relacion` y `Funcion` (hereda de `Relacion`), más
  vistas matemáticas en Plataforma (`anfitriones()`, `funcionAnfitrion()`,
  `relacionSeHospedoCon()`…). Las reglas se reescriben con ellas.
- Cada operación aplica el cambio, verifica las reglas y lo deshace si alguna falla.
- Antes de aplicar, se validan los datos de entrada: el id empieza por la letra de su
  conjunto (u, c, l, r), así U, C, L y R son disjuntos; el correo tiene `@` y no se
  repite; la fecha es AAAA-MM-DD y existe en el calendario.

| Carpeta | Contenido | Nivel |
|---|---|---|
| `src/dominio/` | Entidad, Usuario, Categoria, Alojamiento, Reserva, EstadoReserva | a |
| `src/app/` | Resultado, Plataforma (`PlataformaBase.cpp`, `PlataformaOperaciones.cpp`, `PlataformaReglas.cpp`, `PlataformaVistas.cpp`), DatosEjemplo, Menu | a |
| `src/discretas/` | Conjunto, Relacion, Funcion | b |
| `src/main.cpp` | Crea el Menu y lo ejecuta | a |

## 6. Escenario de prueba

`DatosEjemplo::cargar` crea 9 usuarios (anfitriones u1, u3 y u5), 5 categorías,
5 alojamientos (l1–l5) y 7 reservas (r1–r7). Cumple los mínimos del enunciado:
7 huéspedes, 3 anfitriones y 5 alojamientos. La opción 8 del menú intenta lo prohibido:

| Intento | Resultado | Regla |
|---|---|---|
| u1 reserva su propia cabaña l2 | Rechazado | R3 |
| u1 publica otra vez l1 (igual precio y descripción) | Rechazado | R4 |
| u90 (no registrado) publica una casa | Rechazado | R1 |
| u2 publica en la categoría c9, que no existe | Rechazado | R2 |
| u8 reserva l3 el 2026-12-20, día que ya tiene r2 | Rechazado | R6 |
| u91 (no registrado) reserva l3 | Rechazado | hue: R → U |
| r1, ya completada, pasa a cancelada | Rechazado | solo se sale de pendiente |

Después de cada rechazo los datos quedan iguales (aplicar, verificar y deshacer).
