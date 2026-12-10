# Modelamiento del sistema de publicación y reserva de alojamientos de Airbnb

**Proyecto Final · Matemáticas Discretas I · Grupo 52**

- Miguel Ángel Marín Romero (202477008)
- Kevin Smith Bermeo Rico (202477363)
- Juan Pablo Pillimue Hurtado (202477332)

Docente: Luis Germán Toro Pareja · Diciembre de 2026

---

## 1. Conjuntos del sistema

El sistema se describe con conjuntos finitos. Cada entidad del enunciado (usuarios, anfitriones, alojamientos, categorías y reservas) es un conjunto, y cada registro concreto de la plataforma es un elemento de ese conjunto. Todos los elementos se nombran por un identificador único con un prefijo que indica a qué conjunto pertenecen: $u$ para usuarios, $l$ para alojamientos, $c$ para categorías y $r$ para reservas.

### 1.1. Conjuntos básicos

##### Usuarios.

$\mathcal{U}$ es el conjunto de personas registradas en la plataforma: $$\mathcal{U}= \{u_1, u_2, \dots, u_n\}.$$ Cada usuario $u \in \mathcal{U}$ tiene un identificador único, un nombre, un correo electrónico y una ubicación geográfica. Un usuario puede actuar como huésped, como anfitrión o como ambos.

##### Alojamientos.

$\mathcal{L}$ es el conjunto de alojamientos publicados: $$\mathcal{L}= \{l_1, l_2, \dots, l_m\}.$$ Cada alojamiento $l \in \mathcal{L}$ tiene asignados exactamente un anfitrión, una categoría, un precio por noche y una descripción. Estos datos se modelan como funciones en la sección 3: $\operatorname{anf}(l)$, $\operatorname{cat}(l)$, $\operatorname{pre}(l)$ y $\operatorname{des}(l)$.

##### Categorías.

$\mathcal{C}$ es el conjunto de categorías con que se clasifican los alojamientos, por ejemplo $$\mathcal{C}= \{c_1, c_2, c_3, c_4, c_5\}, \quad
  c_1 = \text{Apartamento},\; c_2 = \text{Casa},\; c_3 = \text{Cabaña},\;
  c_4 = \text{Habitación},\; c_5 = \text{Finca}.$$

##### Reservas.

$\mathcal{R}$ es el conjunto de reservas registradas: $$\mathcal{R}= \{r_1, r_2, \dots, r_k\}.$$ Una reserva vincula a un huésped, un alojamiento y el anfitrión de ese alojamiento, y queda registrada con una fecha y un estado. Por eso cada reserva se puede ver como una tupla del producto cartesiano $$r \;\longmapsto\; (\operatorname{hue}(r),\, \operatorname{alo}(r),\, \operatorname{ane}(r),\, \operatorname{fec}(r),\, \operatorname{est}(r))
  \in \mathcal{U}\times \mathcal{L}\times \mathcal{U}\times \mathcal{F}\times \mathcal{E}.$$

##### Conjuntos auxiliares.

Para describir los atributos se usan además:

- $\mathcal{E}= \{\text{pendiente}, \text{completada}, \text{cancelada}\}$, los estados posibles de una reserva. Es un conjunto definido por extensión y $|\mathcal{E}| = 3$.

- $\mathcal{F}$, el conjunto de fechas, escritas en formato AAAA-MM-DD.

- $\mathcal{T}$, el conjunto de textos (cadenas de caracteres), donde toman valor el nombre, el correo, la ubicación y la descripción.

- $\mathbb{N}^{+} = \{1, 2, 3, \dots\}$, donde toma valor el precio por noche en pesos colombianos.

### 1.2. Conjuntos definidos por comprensión

Los anfitriones y los huéspedes no se guardan aparte: se obtienen de los demás conjuntos. Son subconjuntos de $\mathcal{U}$ definidos por comprensión.

##### Anfitriones.

Un anfitrión es un usuario que tiene al menos un alojamiento publicado: $$\mathcal{A}= \{\, u \in \mathcal{U}\mid \exists l \in \mathcal{L}: \operatorname{anf}(l) = u \,\}.$$

##### Huéspedes.

Un huésped es un usuario que ha hecho al menos una reserva: $$\mathcal{H}= \{\, u \in \mathcal{U}\mid \exists r \in \mathcal{R}: \operatorname{hue}(r) = u \,\}.$$

Definirlos así evita información repetida: si un usuario publica su primer alojamiento pasa a pertenecer a $\mathcal{A}$ sin que haya que registrarlo dos veces. En la simulación ocurre lo mismo: los métodos `anfitriones()` y `huespedes()` de la clase `Plataforma` calculan estos conjuntos a partir de los datos.

### 1.3. Resumen

| Conjunto     | Símbolo       | Elemento | Descripción del elemento                          |
|:-------------|:--------------|:---------|:--------------------------------------------------|
| Usuarios     | $\mathcal{U}$ | $u_i$    | Persona registrada: id, nombre, correo, ubicación |
| Anfitriones  | $\mathcal{A}$ | $u_i$    | Usuario con al menos un alojamiento publicado     |
| Huéspedes    | $\mathcal{H}$ | $u_i$    | Usuario con al menos una reserva                  |
| Alojamientos | $\mathcal{L}$ | $l_j$    | Anfitrión, categoría, precio y descripción        |
| Categorías   | $\mathcal{C}$ | $c_k$    | Nombre de la categoría                            |
| Reservas     | $\mathcal{R}$ | $r_t$    | Huésped, alojamiento, anfitrión, fecha y estado   |
| Estados      | $\mathcal{E}$ | —        | pendiente, completada, cancelada                  |

En el código, cada conjunto básico corresponde a una clase (`Usuario`, `Alojamiento`, `Categoria`, `Reserva`) y a un vector de `Plataforma` que guarda sus elementos; $\mathcal{E}$ corresponde a `enum class EstadoReserva`.

## 2. Propiedades de los conjuntos

### 2.1. Contenencias

Por la forma en que están definidos por comprensión, los anfitriones y los huéspedes son subconjuntos de los usuarios: $$\mathcal{A}\subseteq \mathcal{U}\qquad\text{y}\qquad \mathcal{H}\subseteq \mathcal{U}.$$ *Justificación.* Sea $x \in \mathcal{A}$. Por la definición de $\mathcal{A}$, $x \in \mathcal{U}$ y existe $l \in \mathcal{L}$ con $\operatorname{anf}(l) = x$; en particular $x \in \mathcal{U}$. Como $x$ es arbitrario, $\forall x\,(x \in \mathcal{A}\rightarrow x \in \mathcal{U})$, que es la definición de $\mathcal{A}\subseteq \mathcal{U}$. El mismo argumento vale para $\mathcal{H}$.

Las contenencias pueden ser propias: un usuario recién registrado que no ha publicado ni reservado pertenece a $\mathcal{U}$ pero no a $\mathcal{A}$ ni a $\mathcal{H}$, es decir, $\mathcal{U}\setminus (\mathcal{A}\cup \mathcal{H})$ puede no ser vacío. En el ejemplo de la sección 6 todos los usuarios están activos y $\mathcal{U}\setminus (\mathcal{A}\cup \mathcal{H}) = \varnothing$.

### 2.2. Anfitriones y huéspedes no son disjuntos

El enunciado dice que un usuario puede ser anfitrión y huésped a la vez. Por eso, en general, $$\mathcal{A}\cap \mathcal{H}\neq \varnothing$$ es posible, y los usuarios en $\mathcal{A}\cap \mathcal{H}$ son los que publican alojamientos y además reservan alojamientos de otros. A su vez $\mathcal{A}\cup \mathcal{H}\subseteq \mathcal{U}$ son los usuarios *activos*, y $\mathcal{A}\setminus \mathcal{H}$ son los anfitriones que nunca han reservado. En el ejemplo, $\mathcal{A}\cap \mathcal{H}= \{u_3\}$: $u_3$ publica $l_3$ y reserva $l_4$.

### 2.3. Conjuntos disjuntos entre sí

Los conjuntos básicos no comparten elementos, porque cada identificador tiene un prefijo distinto: $$\mathcal{U}\cap \mathcal{L}= \mathcal{U}\cap \mathcal{C}= \mathcal{U}\cap \mathcal{R}= \mathcal{L}\cap \mathcal{C}= \mathcal{L}\cap \mathcal{R}= \mathcal{C}\cap \mathcal{R}
  = \varnothing .$$ Así, un mismo identificador nunca puede ser a la vez un usuario y un alojamiento. La simulación lo exige: rechaza, por ejemplo, un usuario cuyo identificador no empiece por `u` (sección 5.8).

### 2.4. Unicidad de los elementos

Un conjunto no tiene elementos repetidos: $\{u_1, u_1\} = \{u_1\}$. En el modelo esto significa que no hay dos usuarios con el mismo identificador, ni dos alojamientos, ni dos reservas. Formalmente, la función que asigna a cada usuario su identificador es inyectiva: $$\forall u, v \in \mathcal{U}: \; \operatorname{id}(u) = \operatorname{id}(v) \rightarrow u = v .$$ En la simulación, `Conjunto::agregar` no inserta un elemento que ya está y las operaciones de registro rechazan un identificador repetido.

### 2.5. Cardinalidades

Todos los conjuntos del modelo son finitos. Se cumplen las siguientes relaciones entre sus cardinalidades:

- $|\mathcal{A}| \le |\mathcal{U}|$ y $|\mathcal{H}| \le |\mathcal{U}|$, porque son subconjuntos de $\mathcal{U}$.

- $|\mathcal{A}| \le |\mathcal{L}|$: cada anfitrión tiene al menos un alojamiento y cada alojamiento tiene un solo anfitrión, así que hay al menos tantos alojamientos como anfitriones. (La función $\operatorname{anf}$, con su codominio restringido a $\mathcal{A}$, es sobreyectiva.)

- $|\mathcal{H}| \le |\mathcal{R}|$: cada huésped hizo al menos una reserva y cada reserva tiene un solo huésped.

- $|\mathcal{E}| = 3$ y, para las categorías del ejemplo, $|\mathcal{C}| = 5$.

- Por el principio de inclusión y exclusión, $|\mathcal{A}\cup \mathcal{H}| = |\mathcal{A}| + |\mathcal{H}| - |\mathcal{A}\cap \mathcal{H}|$.

Con los datos del ejemplo, $|\mathcal{U}| = 9$, $|\mathcal{A}| = 3 \le |\mathcal{L}| = 5$, $|\mathcal{H}| = 7 \le |\mathcal{R}| = 7$ y $|\mathcal{A}\cup \mathcal{H}| = 3 + 7 - 1 = 9$ (sección 6.2).

### 2.6. Partición de los alojamientos por categoría

Como cada alojamiento pertenece a exactamente una categoría, los conjuntos $$\mathcal{L}_c = \{\, l \in \mathcal{L}\mid \operatorname{cat}(l) = c \,\}, \qquad c \in \mathcal{C},$$ son disjuntos dos a dos y su unión es $\mathcal{L}$. Si se descartan las categorías sin alojamientos, forman una partición de $\mathcal{L}$. En consecuencia $$|\mathcal{L}| = \sum_{c \in \mathcal{C}} |\mathcal{L}_c| .$$

### 2.7. Propiedades que se verifican en la simulación

La clase `Conjunto` del programa implementa a mano las operaciones usadas en esta sección, y el archivo `pruebas/prueba_base.cpp` comprueba sus propiedades:

| Propiedad ($X, Y$ conjuntos cualesquiera) | Método                               |
|:------------------------------------------|:-------------------------------------|
| $x \in X$                                 | `contiene`                           |
| $X \cup Y$, $X \cap Y$, $X \setminus Y$   | `unir`, `interseccion`, `diferencia` |
| $X \subseteq Y$                           | `esSubconjuntoDe`                    |
| $X = Y$ (doble contenencia)               | `esIgualA`                           |
| $X \cap Y = \varnothing$                  | `sonDisjuntos`                       |
| $|X|$                                     | `cardinalidad`                       |

## 3. Relaciones y funciones

En esta sección se formalizan los vínculos entre las entidades del sistema mediante relaciones binarias y funciones, siguiendo la notación establecida en las secciones 1 y 2.

### 3.1. Relaciones binarias del sistema

El modelo define dos relaciones principales a partir de las entidades básicas:

1.  **Relación de publicación** ($\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$): vincula a cada usuario con los alojamientos que ha publicado en la plataforma. Se define por comprensión como $$\operatorname{Publica}= \{ (u, l) \in \mathcal{U}\times \mathcal{L}\mid \operatorname{anf}(l) = u \}.$$ Su dominio es el conjunto de anfitriones $\operatorname{Dom}(\operatorname{Publica}) = \mathcal{A}= \{u_1, u_3, u_5\}$ y su rango es el total de alojamientos publicados $\operatorname{Ran}(\operatorname{Publica}) = \mathcal{L}= \{l_1, l_2, l_3, l_4, l_5\}$. Con los datos de la sección 6, la relación por extensión es: $$\operatorname{Publica}= \{ (u_1, l_1),\, (u_1, l_2),\, (u_3, l_3),\, (u_5, l_4),\, (u_5, l_5) \}.$$

2.  **Relación de hospedaje** ($\text{SeHospedóCon}\subseteq \mathcal{U}\times \mathcal{U}$): es una relación homogénea sobre $\mathcal{U}$ que vincula a cada huésped con el anfitrión del alojamiento que reservó. Se define por comprensión sobre el conjunto de todas las reservas registradas $\mathcal{R}$ (sin excluir reservas pendientes ni canceladas, pues representan intentos registrados en el historial del sistema): $$\text{SeHospedóCon}= \{ (\operatorname{hue}(r), \operatorname{ane}(r)) \mid r \in \mathcal{R}\}.$$ Con las siete reservas de la sección 6 ($r_1$ a $r_7$, incluyendo $r_3$ con estado $\text{cancelada}$), los pares ordenados obtenidos por extensión son: $$\text{SeHospedóCon}= \{ (u_2, u_1),\, (u_4, u_3),\, (u_6, u_5),\, (u_7, u_1),\, (u_8, u_5),\, (u_9, u_1),\, (u_3, u_5) \}.$$

### 3.2. Propiedades de las relaciones

Las propiedades clásicas (reflexividad, simetría, antisimetría y transitividad) solo aplican a relaciones homogéneas definidas sobre un mismo conjunto ($R \subseteq X \times X$). Por tanto:

- **Análisis sobre $\operatorname{Publica}$:** Dado que $\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$ y los conjuntos son disjuntos ($\mathcal{U}\cap \mathcal{L}= \varnothing$, sección 2), $\operatorname{Publica}$ es una relación heterogénea. En consecuencia, no tiene sentido evaluar reflexividad, simetría, antisimetría ni transitividad sobre ella (por ejemplo, $(u_1, l_1) \in \operatorname{Publica}$, pero $(l_1, u_1)$ ni siquiera pertenece al producto cartesiano $\mathcal{U}\times \mathcal{L}$).

- **Análisis sobre $\text{SeHospedóCon}\subseteq \mathcal{U}\times \mathcal{U}$:** Al ser una relación homogénea sobre $\mathcal{U}$, se evalúa cada propiedad formalmente:

  1.  **Reflexividad** ($\forall u \in \mathcal{U}: (u, u) \in \text{SeHospedóCon}$): **No se cumple**. De hecho, la relación es estrictamente *irreflexiva* ($\forall u \in \mathcal{U}: (u, u) \notin \text{SeHospedóCon}$), tal como se demuestra en la consecuencia C1 (sección 4.5) a partir de la regla de integridad R3 ($\operatorname{hue}(r) \neq \operatorname{ane}(r)$). En el ejemplo, ningún par tiene componentes iguales; por ejemplo, $(u_1, u_1) \notin \text{SeHospedóCon}$.

  2.  **Simetría** ($\forall u, v \in \mathcal{U}: (u, v) \in \text{SeHospedóCon}\rightarrow (v, u) \in \text{SeHospedóCon}$): **No se cumple**. Que un usuario $u$ reserve con un anfitrión $v$ no obliga a que $v$ reserve con $u$. En el ejemplo, $(u_2, u_1) \in \text{SeHospedóCon}$, pero $(u_1, u_2) \notin \text{SeHospedóCon}$ (de hecho, $u_2 \notin \mathcal{A}$).

  3.  **Antisimetría** ($\forall u, v \in \mathcal{U}: ((u, v) \in \text{SeHospedóCon}\wedge (v, u) \in \text{SeHospedóCon}) \rightarrow u = v$): **Se cumple en el ejemplo, pero no es invariante del modelo**. En los datos de la sección 6 no existe ningún par $(u, v)$ cuyo inverso $(v, u)$ también pertenezca a $\text{SeHospedóCon}$, por lo que el antecedente de la implicación es siempre falso y la propiedad resulta verdadera por vacuidad. Sin embargo, el modelo no la impone como regla: si $u_5$ reservara el alojamiento $l_3$ de $u_3$, se tendrían $(u_3, u_5) \in \text{SeHospedóCon}$ y $(u_5, u_3) \in \text{SeHospedóCon}$ con $u_3 \neq u_5$, rompiendo la antisimetría sin violar ninguna regla de integridad.

  4.  **Transitividad** ($\forall u, v, w \in \mathcal{U}: ((u, v) \in \text{SeHospedóCon}\wedge (v, w) \in \text{SeHospedóCon}) \rightarrow (u, w) \in \text{SeHospedóCon}$): **No se cumple**. En el ejemplo tenemos $(u_4, u_3) \in \text{SeHospedóCon}$ (reserva $r_2$) y $(u_3, u_5) \in \text{SeHospedóCon}$ (reserva $r_7$), pero $(u_4, u_5) \notin \text{SeHospedóCon}$, ya que $u_4$ nunca ha reservado un alojamiento de $u_5$.

| Relación                                                        | Reflexiva        | Simétrica | Antisimétrica      | Transitiva |
|:----------------------------------------------------------------|:-----------------|:----------|:-------------------|:-----------|
| $\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$ | No aplica        | No aplica | No aplica          | No aplica  |
| $\text{SeHospedóCon}\subseteq \mathcal{U}\times \mathcal{U}$    | No (irreflexiva) | No        | Sí (en el ejemplo) | No         |

### 3.3. Funciones del modelo y análisis de $\operatorname{Publica}$

Para que una relación $f \subseteq X \times Y$ sea una *función* ($f : X \to Y$), debe cumplir dos condiciones: (i) **existencia** (todo elemento de $X$ tiene al menos una imagen en $Y$) y (ii) **unicidad** (ningún elemento de $X$ tiene más de una imagen en $Y$).

##### ¿Por qué $\operatorname{Publica}$ no es una función de $\mathcal{U}$ en $\mathcal{L}$?

La relación $\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$ falla en ambas condiciones de definición de función:

1.  **Falla la existencia (no es total sobre $\mathcal{U}$):** Los usuarios que actúan únicamente como huéspedes o que están inactivos no publican alojamientos. En el ejemplo, $u_2 \in \mathcal{U}$ no tiene ningún par $(u_2, l) \in \operatorname{Publica}$ (porque $\mathcal{U}\setminus \mathcal{A}= \{u_2, u_4, u_6, u_7, u_8, u_9\} \neq \varnothing$).

2.  **Falla la unicidad (multivaluada):** Un mismo anfitrión puede publicar múltiples alojamientos (propiedad P5, sección 4). En el ejemplo, $(u_1, l_1) \in \operatorname{Publica}$ y $(u_1, l_2) \in \operatorname{Publica}$ con $l_1 \neq l_2$ (y análogamente $u_5$ con $l_4$ y $l_5$).

En cambio, su relación inversa $\operatorname{Publica}^{-1} = \{(l, u) \in \mathcal{L}\times \mathcal{U}\mid \operatorname{anf}(l) = u\}$ **sí es una función total**, denotada precisamente como $\operatorname{anf}: \mathcal{L}\to \mathcal{U}$, porque todo alojamiento tiene asignado un único anfitrión registrado (R1).

##### Resumen de funciones totales del sistema.

Todas las asignaciones estructurales de los alojamientos y reservas se modelan mediante funciones totales:

| Función              | Dominio y codominio             | Significado                                                                                                             |
|:---------------------|:--------------------------------|:------------------------------------------------------------------------------------------------------------------------|
| $\operatorname{anf}$ | $\mathcal{L}\to \mathcal{U}$    | Anfitrión propietario del alojamiento (sobreyectiva sobre $\mathcal{A}$)                                                |
| $\operatorname{cat}$ | $\mathcal{L}\to \mathcal{C}$    | Categoría única asignada al alojamiento (R2)                                                                            |
| $\operatorname{pre}$ | $\mathcal{L}\to \mathbb{N}^{+}$ | Precio por noche en pesos colombianos                                                                                   |
| $\operatorname{des}$ | $\mathcal{L}\to \mathcal{T}$    | Descripción textual del alojamiento                                                                                     |
| $\operatorname{hue}$ | $\mathcal{R}\to \mathcal{U}$    | Huésped que realiza la reserva (sobreyectiva sobre $\mathcal{H}$)                                                       |
| $\operatorname{alo}$ | $\mathcal{R}\to \mathcal{L}$    | Alojamiento objeto de la reserva                                                                                        |
| $\operatorname{ane}$ | $\mathcal{R}\to \mathcal{U}$    | Anfitrión de la reserva, definido por composición $\operatorname{ane}= \operatorname{anf}\circ \operatorname{alo}$ (R5) |
| $\operatorname{fec}$ | $\mathcal{R}\to \mathcal{F}$    | Fecha de la reserva en formato `AAAA-MM-DD`                                                                             |
| $\operatorname{est}$ | $\mathcal{R}\to \mathcal{E}$    | Estado de la reserva ($\text{pendiente}$, $\text{completada}$, $\text{cancelada}$)                                      |

##### Inyectividad y sobreyectividad.

Con los datos de la sección 6 (son los mismos que muestra la opción 5 del menú):

| Función              | Inyectiva   | Sobreyectiva                                                   | Testigo en el ejemplo                                                                                   |
|:---------------------|:------------|:---------------------------------------------------------------|:--------------------------------------------------------------------------------------------------------|
| $\operatorname{anf}$ | No          | Sobre $\mathcal{U}$ no; sobre $\mathcal{A}$ sí                 | $\operatorname{anf}(l_1) = \operatorname{anf}(l_2) = u_1$; $u_2$ no publica nada                        |
| $\operatorname{cat}$ | No          | No                                                             | $\operatorname{cat}(l_1) = \operatorname{cat}(l_3) = c_1$; ningún alojamiento está en $c_2$             |
| $\operatorname{pre}$ | No se exige | No                                                             | En el ejemplo los cinco precios son distintos, pero dos alojamientos podrían costar lo mismo            |
| $\operatorname{des}$ | No se exige | No                                                             | Igual que $\operatorname{pre}$: solo R4 impide repetir la terna completa                                |
| $\operatorname{hue}$ | No se exige | Sobre $\mathcal{U}$ no; sobre $\mathcal{H}$ sí                 | $u_1$ y $u_5$ no reservan; $\mathcal{H}$ es justamente la imagen de $\operatorname{hue}$                |
| $\operatorname{alo}$ | No          | Sí (en el ejemplo)                                             | $\operatorname{alo}(r_1) = \operatorname{alo}(r_6) = l_1$; los cinco alojamientos tienen alguna reserva |
| $\operatorname{ane}$ | No          | Sobre $\mathcal{U}$ no; sobre $\mathcal{A}$ sí (en el ejemplo) | $\operatorname{ane}(r_1) = \operatorname{ane}(r_4) = u_1$                                               |
| $\operatorname{fec}$ | No se exige | No                                                             | R6 permite la misma fecha en alojamientos distintos                                                     |
| $\operatorname{est}$ | No          | Sí                                                             | $\operatorname{est}(r_2) = \operatorname{est}(r_4) = \text{pendiente}$; aparecen los tres estados       |

*No se exige* quiere decir que en el ejemplo la función resulta inyectiva, pero ninguna regla lo obliga: otro conjunto de datos válido podría no serlo.

### 3.4. Composición de funciones

El anfitrión de una reserva es el dueño del alojamiento reservado. Como el codominio de $\operatorname{alo}$ ($\mathcal{L}$) es el dominio de $\operatorname{anf}$, se pueden componer: $$\operatorname{ane}= \operatorname{anf}\circ \operatorname{alo}, \qquad \operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r)) \quad \forall r \in \mathcal{R}.$$ Por ejemplo, $\operatorname{alo}(r_2) = l_3$ y $\operatorname{anf}(l_3) = u_3$, así que $\operatorname{ane}(r_2) = u_3$. Esta igualdad es la regla R5 (sección 5.6), y el programa la comprueba en la opción 5 del menú comparando los pares de $\operatorname{ane}$ con los de $\operatorname{anf}\circ \operatorname{alo}$.

### 3.5. Conexión con el programa

| Clase o método                                                    | Qué representa                                                                                                          |
|:------------------------------------------------------------------|:------------------------------------------------------------------------------------------------------------------------|
| `Relacion`                                                        | Una relación $R \subseteq X \times Y$, guardada como lista de pares $(a, b)$                                            |
| `dominio`, `imagen`                                               | $\operatorname{Dom}(R)$ y $\operatorname{Ran}(R)$                                                                       |
| `esIrreflexiva`, `esSimetrica`, `esAntisimetrica`, `esTransitiva` | Las propiedades de la tabla anterior, cada una como un $\forall$                                                        |
| `esFuncion`                                                       | Unicidad de la imagen; para $\operatorname{Publica}$ da *no*                                                            |
| `Funcion`                                                         | Hereda de `Relacion` porque una función es una relación; su `agregar` rechaza una segunda imagen para el mismo elemento |
| `esTotal`, `esInyectiva`, `esSobreyectiva`                        | Existencia, inyectividad y sobreyectividad sobre un conjunto dado                                                       |
| `compuestaCon`                                                    | $f \circ g$; `anf.compuestaCon(alo)` da $\operatorname{ane}$                                                            |

La opción 5 del menú imprime las funciones con estas propiedades y la opción 6 imprime $\operatorname{Publica}$ y $\text{SeHospedóCon}$ con las suyas.

## 4. Propiedades en lógica de primer orden

En esta sección se expresan con lógica de primer orden las propiedades del modelo. Las fórmulas de este apartado *describen* cómo es el sistema; las condiciones que el sistema *obliga* a cumplir (reglas de integridad) se estudian en la sección 5.

### 4.1. El lenguaje

##### Dominio y variables.

Las variables se escriben con la letra del conjunto al que pertenecen: $u, v \in \mathcal{U}$; $l, l_1, l_2 \in \mathcal{L}$; $c \in \mathcal{C}$; $r, r_1, r_2 \in \mathcal{R}$. Cada cuantificador indica su conjunto: $\forall l \in \mathcal{L}: P(l)$ abrevia $\forall l\,(l \in \mathcal{L}\rightarrow P(l))$ y $\exists l \in \mathcal{L}: P(l)$ abrevia $\exists l\,(l \in \mathcal{L}\wedge P(l))$.

##### Símbolos de función.

Son las funciones del modelo (todas totales): $$\begin{aligned}
  &\operatorname{anf}: \mathcal{L}\to \mathcal{U}, \quad \operatorname{cat}: \mathcal{L}\to \mathcal{C}, \quad \operatorname{pre}: \mathcal{L}\to \mathbb{N}^{+}, \quad
    \operatorname{des}: \mathcal{L}\to \mathcal{T},\\
  &\operatorname{hue}: \mathcal{R}\to \mathcal{U}, \quad \operatorname{alo}: \mathcal{R}\to \mathcal{L}, \quad \operatorname{ane}: \mathcal{R}\to \mathcal{U}, \quad
    \operatorname{fec}: \mathcal{R}\to \mathcal{F}, \quad \operatorname{est}: \mathcal{R}\to \mathcal{E}.
\end{aligned}$$

##### Predicados.

Además de la igualdad ($=$) y la pertenencia ($\in$), se usan dos predicados definidos con las funciones anteriores: $$\begin{aligned}
  \operatorname{Publica}(u, l) &\;:\Longleftrightarrow\; \operatorname{anf}(l) = u, \\
  \text{SeHospedóCon}(u, v) &\;:\Longleftrightarrow\; \exists r \in \mathcal{R}:
      \bigl(\operatorname{hue}(r) = u \wedge \operatorname{ane}(r) = v\bigr).
\end{aligned}$$ $\operatorname{Publica}(u, l)$ se lee \<\<$u$ publica $l$\>\> y $\text{SeHospedóCon}(u, v)$ se lee \<\<$u$ se hospedó con $v$\>\>. Son las relaciones $\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$ y $\text{SeHospedóCon}\subseteq \mathcal{U}\times \mathcal{U}$ de la sección 3.

##### Conectivos.

Se usan $\neg$, $\wedge$, $\vee$, $\rightarrow$ y $\leftrightarrow$. Para el tipo de una función se escribe $\to$ y para la implicación lógica $\rightarrow$.

### 4.2. Propiedades estructurales

Cada propiedad lleva su fórmula, su lectura en español y si se cumple en el ejemplo de la sección 6. P1 a P4 se deducen de las definiciones de $\mathcal{A}$ y $\mathcal{H}$, de que las funciones son totales y de las reglas R1 y R2; P5 a P7 pueden ser verdaderas o falsas según los datos.

P1. Todo alojamiento tiene un anfitrión.  
$$\forall l \in \mathcal{L}: \exists u \in \mathcal{A}: \operatorname{anf}(l) = u .$$ Cada alojamiento lo publica alguien que, por R1, está en $\mathcal{U}$ y, por la definición de $\mathcal{A}$, es anfitrión. Es el ejemplo típico de un $\forall$ seguido de un $\exists$: el anfitrión *depende* del alojamiento.

P2. Todo anfitrión tiene al menos un alojamiento.  
$$\forall u \in \mathcal{A}: \exists l \in \mathcal{L}: \operatorname{anf}(l) = u .$$ Es la definición de $\mathcal{A}$ leída al revés.

P3. Todo huésped hizo al menos una reserva.  
$$\forall u \in \mathcal{H}: \exists r \in \mathcal{R}: \operatorname{hue}(r) = u .$$

P4. Todo alojamiento tiene exactamente una categoría.  
$$\forall l \in \mathcal{L}: \exists c \in \mathcal{C}: \bigl(\operatorname{cat}(l) = c \wedge
       \forall c' \in \mathcal{C}: (\operatorname{cat}(l) = c' \rightarrow c' = c)\bigr),$$ que se abrevia $\forall l \in \mathcal{L}: \exists!\, c \in \mathcal{C}: \operatorname{cat}(l) = c$. La existencia en $\mathcal{C}$ la garantiza R2 y la unicidad viene de que $\operatorname{cat}$ es función: un mismo $l$ no puede tener dos imágenes distintas.

P5. Un anfitrión puede tener varios alojamientos.  
$$\exists l_1, l_2 \in \mathcal{L}: \bigl(l_1 \neq l_2 \wedge \operatorname{anf}(l_1) = \operatorname{anf}(l_2)\bigr).$$ Se cumple en el ejemplo: $l_1$ y $l_2$ son de $u_1$. Equivale a decir que $\operatorname{anf}$ *no* es inyectiva (sección 4.4).

P6. Un usuario puede ser anfitrión y huésped a la vez.  
$$\exists u \in \mathcal{U}: (u \in \mathcal{A}\wedge u \in \mathcal{H}),$$ es decir, $\mathcal{A}\cap \mathcal{H}\neq \varnothing$. Se cumple en el ejemplo con $u_3$, que publica $l_3$ y reserva $l_4$.

P7. No hay un usuario que sea anfitrión de todos los alojamientos.  
$$\neg\, \exists u \in \mathcal{U}: \forall l \in \mathcal{L}: \operatorname{anf}(l) = u .$$ Se cumple en el ejemplo, porque hay tres anfitriones distintos. No es una regla: si un único usuario publicara todo, el modelo seguiría siendo válido y esta fórmula sería falsa.

### 4.3. Orden de los cuantificadores

Cambiar el orden de $\forall$ y $\exists$ cambia el significado. Con los mismos símbolos: $$\begin{aligned}
  &\forall l \in \mathcal{L}: \exists u \in \mathcal{U}: \operatorname{anf}(l) = u
    && \text{(cada alojamiento tiene \emph{algún} anfitrión),}\\
  &\exists u \in \mathcal{U}: \forall l \in \mathcal{L}: \operatorname{anf}(l) = u
    && \text{(hay \emph{un} usuario que es anfitrión de todos).}
\end{aligned}$$ La primera es verdadera en todo estado válido; la segunda es la negación de P7 y es falsa en el ejemplo. La segunda implica la primera, pero no al revés: $\exists\forall$ implica $\forall\exists$, y $\forall\exists$ no implica $\exists\forall$.

### 4.4. Negaciones y contraejemplos

Para refutar una propiedad $\forall$ basta un contraejemplo; para refutar una $\exists$ hay que probar que falla para todos los elementos. Se usan las equivalencias $$\neg\forall x\, P(x) \equiv \exists x\, \neg P(x), \qquad
  \neg\exists x\, P(x) \equiv \forall x\, \neg P(x), \qquad
  \neg(p \rightarrow q) \equiv p \wedge \neg q .$$

##### Ejemplo 1: $\operatorname{anf}$ no es inyectiva.

Que $\operatorname{anf}$ fuera inyectiva se escribiría $\forall l_1, l_2 \in \mathcal{L}: (\operatorname{anf}(l_1) = \operatorname{anf}(l_2) \rightarrow l_1 = l_2)$. Su negación es $$\exists l_1, l_2 \in \mathcal{L}: \bigl(\operatorname{anf}(l_1) = \operatorname{anf}(l_2) \wedge l_1 \neq l_2\bigr),$$ que es P5. En el ejemplo, el contraejemplo es el par $(l_1, l_2)$.

##### Ejemplo 2: $\operatorname{hue}$ es inyectiva en el ejemplo, pero no por regla.

En los datos cada huésped aparece en una sola reserva, así que $\forall r_1, r_2 \in \mathcal{R}: (\operatorname{hue}(r_1) = \operatorname{hue}(r_2) \rightarrow r_1 = r_2)$ es verdadera. No es una propiedad que el sistema obligue a cumplir: si $u_2$ reservara una segunda vez, la fórmula sería falsa y el modelo seguiría siendo válido.

##### Ejemplo 3: \<\<nadie reserva su propio alojamiento\>\>.

Estas dos formas son equivalentes: $$\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{ane}(r)
  \quad\equiv\quad
  \neg\,\exists r \in \mathcal{R}: \operatorname{hue}(r) = \operatorname{ane}(r).$$ La segunda es la que usa el programa al rechazar una reserva: el $r$ que aparece en la negación es el contraejemplo que se muestra en el mensaje de error.

### 4.5. Consecuencias de las reglas

Algunas propiedades no se imponen: se deducen de las reglas R1 a R6 de la sección 5.

##### C1. $\text{SeHospedóCon}$ es irreflexiva.

Es decir, $\forall u \in \mathcal{U}: \neg\,\text{SeHospedóCon}(u, u)$. *Justificación.* Si fuera $\text{SeHospedóCon}(u, u)$ para algún $u$, existiría $r \in \mathcal{R}$ con $\operatorname{hue}(r) = u$ y $\operatorname{ane}(r) = u$, luego $\operatorname{hue}(r) = \operatorname{ane}(r)$, y eso contradice R3.

##### C2. Todo anfitrión de una reserva es un anfitrión del sistema.

Es decir, $\forall r \in \mathcal{R}: \operatorname{ane}(r) \in \mathcal{A}$. *Justificación.* Por R5, $\operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r))$. Como $\operatorname{alo}(r) \in \mathcal{L}$, hay un alojamiento $l = \operatorname{alo}(r)$ cuyo anfitrión es $\operatorname{ane}(r)$; por R1 ese anfitrión está en $\mathcal{U}$ y, por la definición de $\mathcal{A}$, $\operatorname{ane}(r) \in \mathcal{A}$.

##### C3. Un huésped nunca reserva un alojamiento propio.

Es decir, $\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{anf}(\operatorname{alo}(r))$. *Justificación.* Por R5, $\operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r))$; sustituyendo en R3 ($\operatorname{hue}(r) \neq \operatorname{ane}(r)$) queda $\operatorname{hue}(r) \neq \operatorname{anf}(\operatorname{alo}(r))$.

### 4.6. Resumen

|     | Propiedad                                                                                         | ¿Se cumple en el ejemplo? |
|:----|:--------------------------------------------------------------------------------------------------|:--------------------------|
| P1  | Todo alojamiento tiene un anfitrión en $\mathcal{A}$                                              | Sí                        |
| P2  | Todo anfitrión tiene al menos un alojamiento                                                      | Sí                        |
| P3  | Todo huésped hizo al menos una reserva                                                            | Sí                        |
| P4  | Todo alojamiento tiene exactamente una categoría                                                  | Sí                        |
| P5  | Un anfitrión tiene varios alojamientos ($\operatorname{anf}$ no inyectiva)                        | Sí ($l_1, l_2$)           |
| P6  | Hay un usuario en $\mathcal{A}\cap \mathcal{H}$                                                   | Sí ($u_3$)                |
| P7  | Nadie es anfitrión de todos los alojamientos                                                      | Sí                        |
| C1  | $\text{SeHospedóCon}$ es irreflexiva                                                              | Sí                        |
| C2  | $\forall r \in \mathcal{R}: \operatorname{ane}(r) \in \mathcal{A}$                                | Sí                        |
| C3  | $\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{anf}(\operatorname{alo}(r))$ | Sí                        |

En el programa, las propiedades sobre funciones y relaciones se comprueban con las clases `Funcion` y `Relacion`. Por ejemplo, el método `esIrreflexiva` de `Relacion` comprueba C1 sobre la relación $\text{SeHospedóCon}$.

## 5. Reglas de integridad

Una *regla de integridad* es una fórmula que el sistema debe cumplir siempre. El modelo tiene seis, R1 a R6. Cada una se presenta con su fórmula, su lectura, lo que significa que se viole (la negación, que entrega el contraejemplo) y el método de la clase `Plataforma` que la comprueba.

### 5.1. Cómo se aplican

Un estado del sistema (los conjuntos $\mathcal{U}$, $\mathcal{C}$, $\mathcal{L}$, $\mathcal{R}$ con sus funciones) es *válido* cuando cumple todas las reglas a la vez: $$\mathrm{R1} \wedge \mathrm{R2} \wedge \mathrm{R3} \wedge \mathrm{R4} \wedge
  \mathrm{R5} \wedge \mathrm{R6}.$$ Las operaciones que agregan un elemento (registrar un usuario, crear una categoría, publicar un alojamiento y reservar) siguen el mismo patrón:

1.  se aplica el cambio;

2.  se comprueba la conjunción anterior;

3.  si alguna regla es falsa, se deshace el cambio y se informa de qué regla falló y cuál es el contraejemplo.

Antes del paso 1 se revisan los datos de entrada (sección 5.8); si no pasan, la operación se rechaza sin tocar nada. Cambiar el estado de una reserva no necesita los pasos 2 y 3: pasar de *pendiente* a *completada* o a *cancelada* no modifica $\operatorname{anf}$, $\operatorname{cat}$, $\operatorname{hue}$, $\operatorname{alo}$, $\operatorname{ane}$ ni $\operatorname{fec}$, y una reserva cancelada deja de contar en R6, así que ninguna regla puede volverse falsa. Así el sistema pasa siempre de un estado válido a otro estado válido, y una operación rechazada deja los datos exactamente como estaban.

Como cada regla empieza con $\forall$, su negación empieza con $\exists$ ($\neg\forall x\, P(x) \equiv \exists x\, \neg P(x)$). Ese $x$ es el contraejemplo, y es el que el programa muestra: cada método recorre los elementos con un bucle y se detiene en el primero que no cumple $P$.

### 5.2. R1 — Anfitrión registrado

$$\forall l \in \mathcal{L}: \operatorname{anf}(l) \in \mathcal{U}.$$ *Lectura.* El anfitrión de todo alojamiento es un usuario registrado.

*Por qué se usa $\in$ y no $\exists$.* Escribir $\forall l \in \mathcal{L}:
\exists u \in \mathcal{U}: \operatorname{anf}(l) = u$ sería casi lo mismo, pero en un modelo donde $\operatorname{anf}$ es una función $\mathcal{L}\to \mathcal{U}$ esa fórmula es trivial. En el programa el anfitrión se guarda como un identificador de texto, que puede no corresponder a nadie, y R1 pide justamente que el identificador sea un elemento de $\mathcal{U}$.

*Violación.* $\exists l \in \mathcal{L}: \operatorname{anf}(l) \notin \mathcal{U}$. En el ejemplo: $u_{90}$ intenta publicar un alojamiento sin estar registrado.

*Método:* `verificarAnfitrionRegistrado()`.

### 5.3. R2 — Categoría existente y única

$$\forall l \in \mathcal{L}: \operatorname{cat}(l) \in \mathcal{C}.$$ *Lectura.* Todo alojamiento pertenece a una categoría que existe.

La *unicidad* no hace falta escribirla: como $\operatorname{cat}$ es una función, cada alojamiento tiene una sola categoría (propiedad P4 de la sección 4). R2 añade lo que la función no garantiza: que esa categoría sea un elemento de $\mathcal{C}$.

*Violación.* $\exists l \in \mathcal{L}: \operatorname{cat}(l) \notin \mathcal{C}$. En el ejemplo: $u_2$ publica un alojamiento con la categoría $c_9$, que no existe.

*Método:* `verificarCategoriaUnica()`.

### 5.4. R3 — No auto-reserva

$$\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{ane}(r) .$$ *Lectura.* Ningún usuario reserva un alojamiento suyo.

*Violación.* $\exists r \in \mathcal{R}: \operatorname{hue}(r) = \operatorname{ane}(r)$. En el ejemplo: $u_1$ intenta reservar $l_2$, que es su propia cabaña.

*Consecuencia.* $\text{SeHospedóCon}$ es irreflexiva (C1, sección 4.5).

*Método:* `verificarNoAutoReserva()`.

### 5.5. R4 — Sin alojamientos duplicados

$$\forall l_1, l_2 \in \mathcal{L}:
  \bigl(\operatorname{anf}(l_1) = \operatorname{anf}(l_2) \wedge \operatorname{pre}(l_1) = \operatorname{pre}(l_2) \wedge
        \operatorname{des}(l_1) = \operatorname{des}(l_2)\bigr) \rightarrow l_1 = l_2 .$$ *Lectura.* Un anfitrión no puede publicar dos veces el mismo alojamiento con igual precio y descripción.

*Interpretación.* Equivale a decir que la función $l \mapsto (\operatorname{anf}(l), \operatorname{pre}(l), \operatorname{des}(l))$ de $\mathcal{L}$ en $\mathcal{U}\times \mathbb{N}^{+} \times \mathcal{T}$ es inyectiva. Fíjese en que $\operatorname{anf}$ *por sí sola* no es inyectiva (P5): un anfitrión puede tener varios alojamientos, pero distintos entre sí por precio o por descripción.

*Violación.* Por $\neg(p \rightarrow q) \equiv p \wedge \neg q$: $$\exists l_1, l_2 \in \mathcal{L}:
  \bigl(\operatorname{anf}(l_1) = \operatorname{anf}(l_2) \wedge \operatorname{pre}(l_1) = \operatorname{pre}(l_2) \wedge
        \operatorname{des}(l_1) = \operatorname{des}(l_2) \wedge l_1 \neq l_2\bigr).$$ En el ejemplo: $u_1$ vuelve a publicar el apartamento $l_1$, con el mismo precio y la misma descripción.

*Método:* `verificarSinDuplicados()`. Recorre cada pareja $(l_i, l_j)$ con $i < j$ una sola vez, porque la fórmula es simétrica en $l_1$ y $l_2$.

### 5.6. R5 — Coherencia de la reserva

$$\forall r \in \mathcal{R}: \operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r)) .$$ *Lectura.* El anfitrión guardado en una reserva es el dueño del alojamiento reservado. Aquí se usa la composición de funciones: $\operatorname{anf}\circ \operatorname{alo}: \mathcal{R}\to \mathcal{U}$ debe ser igual a $\operatorname{ane}$.

*Violación.* $\exists r \in \mathcal{R}: \operatorname{ane}(r) \neq \operatorname{anf}(\operatorname{alo}(r))$: una reserva que dice tener un anfitrión distinto del dueño real.

*Cómo se evita.* La operación `reservar` no recibe el anfitrión: lo calcula como $\operatorname{anf}(\operatorname{alo}(r))$. Por eso R5 no se puede violar con una operación del menú; se mantiene como regla porque un error de programación o unos datos cargados de otra fuente sí podrían romperla.

*Método:* `verificarCoherenciaReserva()`.

### 5.7. R6 — Sin doble reserva

$$\begin{aligned}
  \forall r_1, r_2 \in \mathcal{R}:\;
  \bigl(&\operatorname{alo}(r_1) = \operatorname{alo}(r_2) \wedge \operatorname{fec}(r_1) = \operatorname{fec}(r_2) \\
        &\wedge\, \operatorname{est}(r_1) \neq \text{cancelada} \wedge \operatorname{est}(r_2) \neq \text{cancelada}\bigr)
  \rightarrow r_1 = r_2 .
\end{aligned}$$ *Lectura.* Un alojamiento no puede tener dos reservas activas el mismo día. Una reserva cancelada deja libre el día, y por eso no cuenta.

*Violación.* $\exists r_1, r_2 \in \mathcal{R}$ distintas, con el mismo alojamiento y la misma fecha, ninguna cancelada. En el ejemplo: $u_8$ intenta reservar $l_3$ el 2026-12-20, día en que ya existe la reserva pendiente $r_2$.

*Método:* `verificarSinDobleReserva()`, con el mismo recorrido de parejas $i < j$ que R4.

### 5.8. Otras condiciones que el sistema comprueba

Además de R1 a R6, las operaciones validan los datos antes de aplicarlos. No son reglas sobre el estado, sino condiciones de entrada que mantienen bien definido el modelo:

- *Los conjuntos básicos son disjuntos.* El identificador de un usuario empieza por `u`, el de una categoría por `c`, el de un alojamiento por `l` y el de una reserva por `r` (sección 1); así $\mathcal{U}\cap \mathcal{L}= \varnothing$ y los demás pares.

- *Unicidad de identificadores y de correo.* La función $\operatorname{id}: \mathcal{U}\to \text{identificadores}$ es inyectiva y dos usuarios no comparten correo.

- *Tipos de las funciones.* En una reserva, el huésped debe ser un elemento de $\mathcal{U}$ ($\operatorname{hue}: \mathcal{R}\to \mathcal{U}$), el alojamiento un elemento de $\mathcal{L}$ ($\operatorname{alo}: \mathcal{R}\to \mathcal{L}$) y la fecha un elemento de $\mathcal{F}$, es decir, una fecha del calendario escrita AAAA-MM-DD ($\operatorname{fec}: \mathcal{R}\to \mathcal{F}$). El precio debe ser positivo ($\operatorname{pre}: \mathcal{L}\to \mathbb{N}^{+}$).

- *Cambio de estado.* Solo una reserva *pendiente* puede pasar a *completada* o a *cancelada*; una reserva en cualquiera de esos dos estados ya no cambia: $$\forall r \in \mathcal{R}:
            \bigl(\operatorname{est}_{\text{antes}}(r) \neq \text{pendiente} \rightarrow
                  \operatorname{est}_{\text{después}}(r) = \operatorname{est}_{\text{antes}}(r)\bigr).$$

### 5.9. Resumen

|     | Fórmula                                                                                        | Se viola cuando…                                 | Método                         |
|:----|:-----------------------------------------------------------------------------------------------|:-------------------------------------------------|:-------------------------------|
| R1  | $\forall l \in \mathcal{L}: \operatorname{anf}(l) \in \mathcal{U}$                             | el anfitrión no está registrado                  | `verificarAnfitrionRegistrado` |
| R2  | $\forall l \in \mathcal{L}: \operatorname{cat}(l) \in \mathcal{C}$                             | la categoría no existe                           | `verificarCategoriaUnica`      |
| R3  | $\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{ane}(r)$                  | alguien reserva lo suyo                          | `verificarNoAutoReserva`       |
| R4  | $(\operatorname{anf}, \operatorname{pre}, \operatorname{des})$ es inyectiva                    | hay un alojamiento repetido                      | `verificarSinDuplicados`       |
| R5  | $\forall r \in \mathcal{R}: \operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r))$ | el anfitrión de la reserva no es el dueño        | `verificarCoherenciaReserva`   |
| R6  | sin dos reservas activas el mismo día                                                          | un alojamiento se reserva dos veces el mismo día | `verificarSinDobleReserva`     |

## 6. Ejemplo del modelo con datos

Este ejemplo es el mismo que carga el programa (`DatosEjemplo::cargar`), de modo que cada tabla del informe se puede comparar con la salida de la simulación. Cumple los mínimos del enunciado: al menos 6 huéspedes (hay 7), 3 anfitriones (hay 3) y 4 alojamientos (hay 5).

### 6.1. Los conjuntos

##### Usuarios $\mathcal{U}$

($|\mathcal{U}| = 9$).

| Id    | Nombre                      | Ubicación  | Rol                  |
|:------|:----------------------------|:-----------|:---------------------|
| $u_1$ | Mariana Ospina Cardona      | Tuluá      | anfitriona           |
| $u_2$ | Santiago Quintero Rivas     | Cali       | huésped              |
| $u_3$ | Valentina Mejía Ortiz       | Buga       | anfitriona y huésped |
| $u_4$ | Andrés Felipe Cuéllar Parra | Palmira    | huésped              |
| $u_5$ | Camilo Restrepo Lozano      | Cartago    | anfitrión            |
| $u_6$ | Laura Gómez Arango          | Tuluá      | huésped              |
| $u_7$ | Julián Herrera Muñoz        | Sevilla    | huésped              |
| $u_8$ | Daniela Rojas Vélez         | Roldanillo | huésped              |
| $u_9$ | Sebastián Torres Mora       | Zarzal     | huésped              |

(El correo de cada usuario aparece en el programa; aquí no se necesita.)

##### Categorías $\mathcal{C}$

($|\mathcal{C}| = 5$): $c_1 = \text{Apartamento}$, $c_2 = \text{Casa}$, $c_3 = \text{Cabaña}$, $c_4 = \text{Habitación}$, $c_5 = \text{Finca}$.

##### Alojamientos $\mathcal{L}$

($|\mathcal{L}| = 5$). Precio por noche en pesos colombianos.

| $l$   | $\operatorname{anf}(l)$ | $\operatorname{cat}(l)$ | $\operatorname{pre}(l)$ | $\operatorname{des}(l)$                            |
|:------|:------------------------|:------------------------|------------------------:|:---------------------------------------------------|
| $l_1$ | $u_1$                   | $c_1$                   |                 180 000 | Apartamento de dos habitaciones cerca al centro    |
| $l_2$ | $u_1$                   | $c_3$                   |                 260 000 | Cabaña con vista a la montaña y zona de asados     |
| $l_3$ | $u_3$                   | $c_1$                   |                 150 000 | Apartamento amoblado con wifi y parqueadero        |
| $l_4$ | $u_5$                   | $c_5$                   |                 450 000 | Finca con piscina para grupos de hasta 12 personas |
| $l_5$ | $u_5$                   | $c_4$                   |                  70 000 | Habitación privada cerca a la universidad          |

##### Reservas $\mathcal{R}$

($|\mathcal{R}| = 7$). Cada reserva es la tupla $(\operatorname{hue}(r), \operatorname{alo}(r), \operatorname{ane}(r), \operatorname{fec}(r), \operatorname{est}(r))$.

| $r$   | $\operatorname{hue}(r)$ | $\operatorname{alo}(r)$ | $\operatorname{ane}(r)$ | $\operatorname{fec}(r)$ | $\operatorname{est}(r)$ |
|:------|:------------------------|:------------------------|:------------------------|:------------------------|:------------------------|
| $r_1$ | $u_2$                   | $l_1$                   | $u_1$                   | 2026-12-14              | completada              |
| $r_2$ | $u_4$                   | $l_3$                   | $u_3$                   | 2026-12-20              | pendiente               |
| $r_3$ | $u_6$                   | $l_4$                   | $u_5$                   | 2026-12-24              | cancelada               |
| $r_4$ | $u_7$                   | $l_2$                   | $u_1$                   | 2026-12-27              | pendiente               |
| $r_5$ | $u_8$                   | $l_5$                   | $u_5$                   | 2027-01-05              | pendiente               |
| $r_6$ | $u_9$                   | $l_1$                   | $u_1$                   | 2027-01-10              | pendiente               |
| $r_7$ | $u_3$                   | $l_4$                   | $u_5$                   | 2027-01-15              | pendiente               |

### 6.2. Conjuntos calculados y cardinalidades

Se calculan a partir de las tablas anteriores: $$\begin{aligned}
  \mathcal{A}&= \{u_1, u_3, u_5\}, \\
  \mathcal{H}&= \{u_2, u_3, u_4, u_6, u_7, u_8, u_9\}, \\
  \mathcal{A}\cap \mathcal{H}&= \{u_3\}, \\
  \mathcal{A}\cup \mathcal{H}&= \{u_1, \dots, u_9\} = \mathcal{U}.
\end{aligned}$$ Las cardinalidades cumplen lo visto en la sección 2: $|\mathcal{A}\cup \mathcal{H}| = |\mathcal{A}| + |\mathcal{H}| - |\mathcal{A}\cap \mathcal{H}| = 3 + 7 - 1 = 9 = |\mathcal{U}|$, además de $|\mathcal{A}| = 3 \le |\mathcal{L}| = 5$ y $|\mathcal{H}| = 7 \le |\mathcal{R}| = 7$. La partición de $\mathcal{L}$ por categoría es $$\mathcal{L}_{c_1} = \{l_1, l_3\},\;
  \mathcal{L}_{c_2} = \varnothing,\;
  \mathcal{L}_{c_3} = \{l_2\},\;
  \mathcal{L}_{c_4} = \{l_5\},\;
  \mathcal{L}_{c_5} = \{l_4\},$$ con $2 + 0 + 1 + 1 + 1 = 5 = |\mathcal{L}|$. La categoría $c_2$ (Casa) existe pero no tiene alojamientos; por eso se descartó al formar la partición (sección 2).

La relación $\operatorname{Publica}$ es $\{(u_1, l_1), (u_1, l_2), (u_3, l_3), (u_5, l_4), (u_5, l_5)\}$ y la relación $\text{SeHospedóCon}$ es $$\text{SeHospedóCon}= \{(u_2, u_1), (u_3, u_5), (u_4, u_3), (u_6, u_5), (u_7, u_1),
                    (u_8, u_5), (u_9, u_1)\},$$ con $|\text{SeHospedóCon}| = 7$. Ningún par tiene la forma $(u, u)$: es irreflexiva (C1).

### 6.3. Las propiedades en el ejemplo

Las propiedades de la sección 4 se comprueban sobre los datos:

- **P5**: $\operatorname{anf}(l_1) = \operatorname{anf}(l_2) = u_1$ con $l_1 \neq l_2$, así que $\operatorname{anf}$ no es inyectiva. Lo mismo pasa con $u_5$ ($l_4$ y $l_5$).

- **P6**: $u_3 \in \mathcal{A}\cap \mathcal{H}$: publica $l_3$ y reserva $l_4$ (reserva $r_7$).

- **P7**: hay tres anfitriones distintos, así que ningún usuario cumple $\forall l : \operatorname{anf}(l) = u$.

- **C2**: $\operatorname{ane}(r) \in \{u_1, u_3, u_5\} = \mathcal{A}$ para las siete reservas.

### 6.4. Las reglas en el ejemplo

El estado inicial cumple las seis reglas de la sección 5:

| Regla | Comprobación sobre los datos                                                                                                                                                                 |
|:------|:---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| R1    | $\operatorname{anf}$ toma los valores $u_1, u_1, u_3, u_5, u_5$, todos en $\mathcal{U}$.                                                                                                     |
| R2    | $\operatorname{cat}$ toma los valores $c_1, c_3, c_1, c_5, c_4$, todos en $\mathcal{C}$.                                                                                                     |
| R3    | En ninguna reserva coinciden $\operatorname{hue}(r)$ y $\operatorname{ane}(r)$: los pares son $(u_2,u_1), (u_4,u_3), (u_6,u_5), (u_7,u_1), (u_8,u_5), (u_9,u_1), (u_3,u_5)$.                 |
| R4    | Las ternas $(\operatorname{anf}, \operatorname{pre}, \operatorname{des})$ de los cinco alojamientos son distintas.                                                                           |
| R5    | En las siete reservas, $\operatorname{ane}(r) = \operatorname{anf}(\operatorname{alo}(r))$; por ejemplo $\operatorname{anf}(\operatorname{alo}(r_2)) =                                       
              \operatorname{anf}(l_3) = u_3 = \operatorname{ane}(r_2)$.                                                                                                                                |
| R6    | Los dos alojamientos con más de una reserva son $l_1$ ($r_1$ el 2026-12-14 y $r_6$ el 2027-01-10) y $l_4$ ($r_3$ el 2026-12-24 y $r_7$ el 2027-01-15): en cada uno las fechas son distintas. |

### 6.5. Conflictos evitados

Con la opción 8 del menú (`DatosEjemplo::probarConflictos`), el programa intenta siete operaciones que el modelo prohíbe. Todas son rechazadas y los datos quedan como estaban: en los casos 1 a 5 se aplica el cambio, se comprueban las reglas y se deshace; en los casos 6 y 7 la operación se rechaza antes de aplicarse, porque falla una condición de entrada. Para cada una se da el *contraejemplo*, es decir, el elemento que hace falsa la fórmula.

| \#  | Intento                                                                | Regla                                            | Contraejemplo                                                                                                                                      |
|:---:|:-----------------------------------------------------------------------|:-------------------------------------------------|:---------------------------------------------------------------------------------------------------------------------------------------------------|
|  1  | $u_1$ intenta reservar $l_2$, su propia cabaña ($r_{90}$)              | R3                                               | $\operatorname{hue}(r_{90}) = u_1 = \operatorname{ane}(r_{90})$                                                                                    |
|  2  | $u_1$ publica otra vez $l_1$ con igual precio y descripción ($l_{90}$) | R4                                               | $\operatorname{anf}(l_1) = \operatorname{anf}(l_{90}) = u_1$, $\operatorname{pre}= 180\,000$ y $\operatorname{des}$ iguales, con $l_1 \neq l_{90}$ |
|  3  | $u_{90}$, que no está registrado, publica una casa ($l_{91}$)          | R1                                               | $\operatorname{anf}(l_{91}) = u_{90} \notin \mathcal{U}$                                                                                           |
|  4  | $u_2$ publica en la categoría $c_9$ ($l_{92}$)                         | R2                                               | $\operatorname{cat}(l_{92}) = c_9 \notin \mathcal{C}$                                                                                              |
|  5  | $u_8$ reserva $l_3$ el 2026-12-20 ($r_{91}$), día que ya tiene $r_2$   | R6                                               | $\operatorname{alo}(r_2) = \operatorname{alo}(r_{91}) = l_3$, misma fecha, ninguna cancelada, $r_2 \neq r_{91}$                                    |
|  6  | $u_{91}$, que no está registrado, reserva $l_3$ ($r_{92}$)             | $\operatorname{hue}: \mathcal{R}\to \mathcal{U}$ | $\operatorname{hue}(r_{92}) = u_{91} \notin \mathcal{U}$                                                                                           |
|  7  | Pasar $r_1$, ya completada, a cancelada                                | cambio de estado                                 | $\operatorname{est}(r_1) = \text{completada} \neq \text{pendiente}$                                                                                |

Observaciones:

- Los casos 1 a 5 son violaciones de R3, R4, R1, R2 y R6. En cada uno solo falla una regla; el resto se sigue cumpliendo.

- Los casos 6 y 7 no violan R1 a R6, sino las condiciones de entrada de la sección 5.8: el primero, el tipo de la función $\operatorname{hue}$; el segundo, la regla de cambio de estado.

- R5 no aparece en la tabla porque ninguna operación del programa puede violarla: $\operatorname{ane}(r)$ nunca se recibe, se calcula como $\operatorname{anf}(\operatorname{alo}(r))$.

- Los identificadores de la serie 90 ($r_{90}$, $l_{90}$, $u_{90}$, …) se reservan para estos intentos, para que no choquen con lo que se cree a mano en el menú. Como todos se rechazan, ninguno llega a ser elemento de $\mathcal{U}$, $\mathcal{L}$ o $\mathcal{R}$.

## 7. Simulación en C++

El modelo se implementó como un programa de consola en C++17 que permite consultar el sistema y operar sobre él: registrar usuarios, publicar alojamientos, reservar y cambiar el estado de una reserva. El programa no usa librerías externas: los contenedores de la biblioteca estándar (`std::vector`, `std::string`) solo guardan datos, y las operaciones de conjuntos, relaciones y funciones están escritas a mano. Son unas 1 600 líneas en 30 archivos, más un archivo de pruebas, y cada función tiene un comentario que dice qué hace, qué recibe y qué devuelve.

### 7.1. Cómo compilar y ejecutar

Se necesita `g++` con soporte de C++17. En Visual Studio Code basta abrir la carpeta del proyecto y presionar F5. Desde PowerShell (Windows), en la carpeta raíz:

``` text
g++ -std=c++17 -Wall -Wextra -Isrc (Get-ChildItem src -Recurse -Filter *.cpp).FullName -o airbnb
.\airbnb.exe
```

En Linux, macOS o Git Bash:

``` text
g++ -std=c++17 -Wall -Wextra -Isrc src/*.cpp src/*/*.cpp -o airbnb && ./airbnb
```

El programa compila sin errores ni advertencias, incluso con `-Wpedantic`. Al arrancar carga los datos de la sección 6 y muestra el menú.

### 7.2. Estructura del programa

Cada parte del código corresponde a una parte del modelo:

| Carpeta o archivo                                                                  | Qué es en el modelo                                                                                                                                                                                                                                                                                                                                                 |
|:-----------------------------------------------------------------------------------|:--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `src/dominio/` (`Usuario`, `Categoria`, `Alojamiento`, `Reserva`, `EstadoReserva`) | Los elementos de $\mathcal{U}$, $\mathcal{C}$, $\mathcal{L}$ y $\mathcal{R}$, y el conjunto $\mathcal{E}= \{\text{pendiente}, \text{completada}, \text{cancelada}\}$ (sección 1)                                                                                              |
| `src/app/PlataformaBase.cpp`                                                       | Guarda $\mathcal{U}$, $\mathcal{C}$, $\mathcal{L}$ y $\mathcal{R}$ y responde preguntas de pertenencia ($x \in \mathcal{U}$)                                                                                                                                                                                                                                        |
| `src/app/PlataformaOperaciones.cpp`                                                | Registrar, publicar, reservar y cambiar el estado, con el patrón *aplicar, verificar y deshacer* (sección 7.4)                                                                                                                                                |
| `src/app/PlataformaReglas.cpp`                                                     | Las reglas R1 a R6 de la sección 5, cada una como un $\forall$                                                                                                                                                                                                              |
| `src/app/PlataformaVistas.cpp`                                                     | $\mathcal{A}$ y $\mathcal{H}$ por comprensión, las funciones $\operatorname{anf}$, $\operatorname{cat}$, $\operatorname{hue}$, $\operatorname{alo}$, $\operatorname{ane}$ y las relaciones $\operatorname{Publica}$ y $\text{SeHospedóCon}$ (sección 3) |
| `src/discretas/Conjunto`                                                           | $\in$, $\cup$, $\cap$, $\setminus$, $\subseteq$, igualdad por doble contenencia, disjuntos y cardinalidad (sección 2)                                                                                                                                                     |
| `src/discretas/Relacion`, `Funcion`                                                | Pares ordenados, dominio, imagen, propiedades de las relaciones, inyectividad, sobreyectividad y composición                                                                                                                                                                                                                                                        |
| `src/app/DatosEjemplo`, `Menu`, `main.cpp`                                         | El escenario de la sección 6, los conflictos de la opción 8 y el menú interactivo                                                                                                                                                                                                 |

Algunas decisiones de diseño siguen directamente al modelo:

- No hay clases `Anfitrion` ni `Huesped`. Igual que en la sección 1, $\mathcal{A}$ y $\mathcal{H}$ no se guardan: se calculan como la imagen de $\operatorname{anf}$ y de $\operatorname{hue}$ cada vez que se necesitan.

- Un alojamiento guarda el *identificador* de su anfitrión y de su categoría, no un puntero al objeto. Así $\operatorname{anf}(l)$ puede nombrar a alguien que no está en $\mathcal{U}$, y las reglas R1 y R2 ($\operatorname{anf}(l) \in \mathcal{U}$, $\operatorname{cat}(l) \in \mathcal{C}$) tienen algo real que comprobar.

- Solo la clase `Menu` lee del teclado y escribe en pantalla. Las operaciones de `Plataforma` devuelven un `Resultado`: éxito, o error con el mensaje que explica qué regla falló.

### 7.3. De la fórmula al código

Cada regla de integridad es una fórmula $\forall x \in X : P(x)$, y en el código es un ciclo que recorre $X$. Por ejemplo, R3 ($\forall r \in \mathcal{R}: \operatorname{hue}(r) \neq \operatorname{ane}(r)$) queda así:

``` cpp
Resultado Plataforma::verificarNoAutoReserva() const {
    for (const Reserva& r : reservas) {
        if (r.getIdHuesped() == r.getIdAnfitrion()) {
            return Resultado::error("R3: en " + r.getId() + " el usuario " +
                   r.getIdHuesped() + " intenta reservar su propio alojamiento.");
        }
    }
    return Resultado::ok("R3 se cumple.");
}
```

Si algún $r$ cumple $\operatorname{hue}(r) = \operatorname{ane}(r)$, el ciclo se detiene y lo devuelve: ese $r$ es el testigo de $\exists r \in \mathcal{R}: \operatorname{hue}(r) = \operatorname{ane}(r)$, que es la negación de R3 ($\neg\forall x\, P(x) \equiv \exists x\, \neg P(x)$). Si el ciclo termina sin encontrarlo, la regla se cumple. Del mismo modo, un $\exists$ es un ciclo que se detiene en el primer elemento que cumple; así funciona `Conjunto::contiene`. En R4 y R6, que comparan parejas, el segundo ciclo empieza en $j = i + 1$: cada pareja se revisa una sola vez y ningún elemento se compara consigo mismo.

El método `verificarReglas` es la conjunción $\mathrm{R1} \wedge \mathrm{R2} \wedge \cdots \wedge \mathrm{R6}$: llama a las seis reglas en orden y se detiene en la primera falsa, igual que el operador `&&` de C++.

### 7.4. Aplicar, verificar y deshacer

Las operaciones que agregan un elemento siguen el patrón de la sección 5.1. Por ejemplo, al publicar un alojamiento:

``` cpp
if (!tienePrefijo(id, 'l'))  return Resultado::error(...);   // datos de entrada
if (existeAlojamiento(id))   return Resultado::error(...);
if (precio <= 0)             return Resultado::error(...);
alojamientos.push_back(Alojamiento(id, idAnfitrion, idCategoria, precio, descripcion));
Resultado r = verificarReglas();                             // R1 a R6
if (!r.esExito()) {
    alojamientos.pop_back();                                 // deshacer
    return r;
}
```

Primero se revisan los datos de entrada de la sección 5.8: el prefijo del identificador, que no esté repetido, el precio positivo y, según la operación, el correo o la fecha. Luego se agrega el elemento, se comprueban las seis reglas y, si alguna falla, `pop_back` quita lo que se acababa de agregar.

Esto hace que R1 a R6 sean *invariantes*. Al iniciar, los cuatro conjuntos están vacíos y toda fórmula $\forall x \in \varnothing : P(x)$ es verdadera. Si el estado es válido antes de una operación, después de ella también lo es: o el nuevo estado cumple las seis reglas, o la operación se deshace y el estado queda igual. Por inducción sobre el número de operaciones, el sistema siempre está en un estado válido. Los datos de ejemplo se cargan con las mismas operaciones, así que también pasan por esta verificación.

### 7.5. El menú

| Opción  | Qué hace                              | Relación con el informe                                                                                                                                                                                                                                                                                      |
|:-------:|:--------------------------------------|:-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 1, 2, 3 | Ver usuarios, alojamientos y reservas | Tablas de la sección 6                                                                                                                                                                                                     |
|    4    | Ver conjuntos                         | $\mathcal{U}$, $\mathcal{A}$, $\mathcal{H}$, $\mathcal{C}$, $\mathcal{L}$, $\mathcal{R}$ y sus propiedades (secciones 1 y 2) |
|    5    | Ver funciones                         | $\operatorname{anf}$, $\operatorname{cat}$, $\operatorname{hue}$, $\operatorname{alo}$, $\operatorname{ane}$ y $\operatorname{ane}= \operatorname{anf}\circ \operatorname{alo}$ (sección 3)      |
|    6    | Ver relaciones                        | $\operatorname{Publica}$ y $\text{SeHospedóCon}$ con sus propiedades                                                                                                                                                                                                                                         |
|    7    | Verificar reglas                      | R1 a R6 sobre los datos actuales (sección 5)                                                                                                                                                                         |
|    8    | Probar conflictos                     | Los siete intentos prohibidos de la sección 6.5                                                                                                                                                      |
|    9    | Registrar usuario                     | Agrega un elemento a $\mathcal{U}$                                                                                                                                                                                                                                                                           |
|   10    | Publicar alojamiento                  | Agrega un elemento a $\mathcal{L}$                                                                                                                                                                                                                                                                           |
|   11    | Reservar                              | Agrega un elemento a $\mathcal{R}$; $\operatorname{ane}(r)$ se calcula como $\operatorname{anf}(\operatorname{alo}(r))$                                                                                                                                                                                      |
|   12    | Cambiar estado                        | De pendiente a completada o cancelada                                                                                                                                                                                                                                                                        |
|    0    | Salir                                 |                                                                                                                                                                                                                                                                                                              |

### 7.6. Recorrido de la simulación

Esta es la salida real del programa con los datos de ejemplo. La opción 4 muestra los conjuntos y comprueba las propiedades de la sección 2:

``` text
Conjuntos:
  U = {u1, u2, u3, u4, u5, u6, u7, u8, u9}   |U| = 9
  A = {u1, u3, u5}   (anfitriones)
  H = {u2, u4, u6, u7, u8, u9, u3}   (huéspedes)
  C = {c1, c2, c3, c4, c5}
  L = {l1, l2, l3, l4, l5}
  R = {r1, r2, r3, r4, r5, r6, r7}
Propiedades:
  A ⊆ U: sí
  H ⊆ U: sí
  A ∩ H = {u3}  (son anfitriones y huéspedes)
  U − (A ∪ H) = ∅  (usuarios inactivos)
  |A| ≤ |L|: sí
```

El orden en que aparece $\mathcal{H}$ no importa: en un conjunto solo cuenta qué elementos están.

La opción 5 muestra las funciones como conjuntos de pares y comprueba R5 con la composición:

``` text
Funciones:
  anf: L → U = {(l1, u1), (l2, u1), (l3, u3), (l4, u5), (l5, u5)}
     total: sí · inyectiva: no · sobreyectiva sobre U: no · sobreyectiva sobre A: sí
  cat: L → C = {(l1, c1), (l2, c3), (l3, c1), (l4, c5), (l5, c4)}
     total: sí · inyectiva: no
  hue: R → U = {(r1, u2), (r2, u4), (r3, u6), (r4, u7), (r5, u8), (r6, u9), (r7, u3)}
     total: sí · sobreyectiva sobre H: sí
  alo: R → L = {(r1, l1), (r2, l3), (r3, l4), (r4, l2), (r5, l5), (r6, l1), (r7, l4)}
  ane: R → U = {(r1, u1), (r2, u3), (r3, u5), (r4, u1), (r5, u5), (r6, u1), (r7, u5)}
  anf ∘ alo = {(r1, u1), (r2, u3), (r3, u5), (r4, u1), (r5, u5), (r6, u1), (r7, u5)}
  ¿ane = anf ∘ alo? (R5 con composición): sí
```

La opción 7 comprueba que el estado inicial es válido:

``` text
Reglas de integridad:
  [OK] R1 se cumple.
  [OK] R2 se cumple.
  [OK] R3 se cumple.
  [OK] R4 se cumple.
  [OK] R5 se cumple.
  [OK] R6 se cumple.
```

La opción 8 intenta las siete operaciones prohibidas de la sección 6.5. Cada mensaje nombra la regla que falla y el contraejemplo:

``` text
Conflictos evitados:
  Intento: u1 intenta reservar su propia cabaña l2
    [RECHAZADO] R3: en r90 el usuario u1 intenta reservar su propio alojamiento.
  Intento: u1 publica otra vez el apartamento de l1 (mismo precio y descripción)
    [RECHAZADO] R4: l1 y l90 tienen el mismo anfitrión, precio y descripción.
  Intento: u90 (no registrado) intenta publicar una casa
    [RECHAZADO] R1: el anfitrión u90 de l91 no está registrado.
  Intento: u2 publica con la categoría c9, que no existe
    [RECHAZADO] R2: la categoría c9 de l92 no existe.
  Intento: u8 intenta reservar l3 el 2026-12-20, día que ya tiene r2
    [RECHAZADO] R6: r2 y r91 reservan l3 el mismo día (2026-12-20).
  Intento: u91 (no registrado) intenta reservar l3
    [RECHAZADO] El huésped u91 no está registrado (hue: R -> U).
  Intento: Volver a cambiar r1, que ya está completada
    [RECHAZADO] La reserva r1 ya está completada y no puede cambiar.
```

Por último, una sesión con la opción 11 muestra una reserva aceptada, una rechazada por R6 y una aceptada en un día que había quedado libre porque la reserva $r_3$ está cancelada:

``` text
Opción: 11
  id (ej. r8): r8
  id del huésped: u2
  id del alojamiento: l2
  fecha (AAAA-MM-DD): 2027-03-01
  [OK] Reserva r8: u2 reserva l2 el 2027-03-01.
Opción: 11
  id (ej. r8): r9
  id del huésped: u4
  id del alojamiento: l2
  fecha (AAAA-MM-DD): 2027-03-01
  [RECHAZADO] R6: r8 y r9 reservan l2 el mismo día (2027-03-01).
Opción: 11
  id (ej. r8): r10
  id del huésped: u6
  id del alojamiento: l4
  fecha (AAAA-MM-DD): 2026-12-24
  [OK] Reserva r10: u6 reserva l4 el 2026-12-24.
```

### 7.7. Pruebas automáticas

El archivo `pruebas/prueba_base.cpp` hace 53 comprobaciones automáticas, agrupadas en cinco bloques: operaciones de `Conjunto`; operaciones de la plataforma; `Relacion` y `Funcion`; el escenario de ejemplo con las reglas; y los conflictos de la opción 8 después de crear datos a mano. Entre otras cosas comprueban que cada intento prohibido lo detiene la regla correcta, que tras un rechazo los datos no cambian, que $\text{SeHospedóCon}$ es irreflexiva, que $\operatorname{ane}= \operatorname{anf}\circ \operatorname{alo}$, que una fecha como 2027-13-01 se rechaza y que 2028-02-29 se acepta porque 2028 es bisiesto. Se compilan con todos los archivos menos `main.cpp`:

``` text
g++ -std=c++17 -Wall -Wextra -Isrc pruebas\prueba_base.cpp `
  (Get-ChildItem src -Recurse -Filter *.cpp | Where-Object Name -ne 'main.cpp').FullName `
  -o prueba_base
.\prueba_base.exe
```

Las 53 comprobaciones dan OK y el programa termina con el mensaje `Todo bien.`

## 8. Conclusiones

El modelamiento formal del sistema de publicación y reserva de alojamientos mediante conjuntos, relaciones, funciones y lógica de primer orden permitió traducir reglas de negocio cotidianas en invariantes matemáticos verificables sin ambigüedad. Definir subconjuntos por comprensión como $\mathcal{A}$ y $\mathcal{H}$ a partir de $\mathcal{U}$, en lugar de almacenarlos como entidades independientes, elimina la redundancia de datos y evita inconsistencias de sincronización cuando un usuario cambia de rol o actúa simultáneamente como anfitrión y huésped ($\mathcal{A}\cap \mathcal{H}\neq \varnothing$).

Asimismo, la distinción entre relaciones y funciones resultó determinante para estructurar la arquitectura del sistema: mientras la relación $\operatorname{Publica}\subseteq \mathcal{U}\times \mathcal{L}$ es de uno a muchos (impidiendo modelarla como función de $\mathcal{U}$ en $\mathcal{L}$), su inversa $\operatorname{anf}: \mathcal{L}\to \mathcal{U}$ y la composición $\operatorname{ane}= \operatorname{anf}\circ \operatorname{alo}$ garantizan que cada alojamiento y cada reserva tengan un propietario único y trazable. Por su parte, las reglas de integridad R1 a R6 formalizadas con cuantificadores universales permiten detectar y bloquear estados inválidos —como auto-reservas, publicaciones duplicadas o colisiones de fecha en un mismo alojamiento— antes de comprometer el estado del sistema.

En el contexto de los sistemas reales de comercio electrónico y plataformas colaborativas como Airbnb, este enfoque constituye la base conceptual del diseño de bases de datos relacionales (llaves primarias, llaves foráneas y restricciones `UNIQUE` o `CHECK`) y de la validación transaccional en el *backend*. No obstante, el análisis crítico evidencia limitaciones propias de un modelo discreto estático: las reservas se abstraen como fechas puntuales en lugar de intervalos continuos de entrada y salida, y no se incorporan aspectos operativos como pasarelas de pago, reputación o políticas dinámicas de reembolso. Aun así, el prototipo en C++ demuestra que las estructuras discretas fundamentan directamente la integridad del software en producción.
