# Proyecto final de Matemáticas Discretas I: modelo de Airbnb (Grupo 52)

Simulación en C++ de un sistema de publicación y reserva de alojamientos
inspirado en Airbnb. El modelo matemático (conjuntos, relaciones, funciones y
lógica de primer orden) está en el informe
`Informe_ProyectoFinal_Grupo52.pdf`, que va en el mismo .zip; este programa lo
implementa y permite interactuar con él.

## Contenido

```
.
├── Informe_ProyectoFinal_Grupo52.pdf   # El informe
├── src/
│   ├── dominio/      # Usuario, Categoria, Alojamiento, Reserva, EstadoReserva (elementos de U, C, L, R y E)
│   ├── app/          # Plataforma (operaciones, reglas R1–R6, vistas), DatosEjemplo, Menu, Resultado
│   ├── discretas/    # Conjunto, Relacion, Funcion, escritas a mano
│   └── main.cpp      # Carga los datos de ejemplo y abre el menú
├── pruebas/
│   └── prueba_base.cpp   # 53 comprobaciones automáticas
└── README.md
```

En el repositorio de GitHub está además la fuente LaTeX del informe (`informe/`).

## Cómo compilar y ejecutar

Se necesita `g++` con C++17 (MinGW en Windows, o `g++` en Linux/Mac). No hay
dependencias externas.

- **VS Code:** en el repositorio, que trae la configuración en `.vscode/`, presiona **F5**.
- **PowerShell (Windows)**, desde esta carpeta:

  ```powershell
  g++ -std=c++17 -Wall -Wextra -Isrc (Get-ChildItem src -Recurse -Filter *.cpp).FullName -o airbnb
  .\airbnb.exe
  ```

- **Linux, Mac o Git Bash:**

  ```bash
  g++ -std=c++17 -Wall -Wextra -Isrc src/*.cpp src/*/*.cpp -o airbnb && ./airbnb
  ```

## Pruebas

Se compilan con todos los `.cpp` menos `main.cpp`:

```powershell
g++ -std=c++17 -Wall -Wextra -Isrc pruebas\prueba_base.cpp (Get-ChildItem src -Recurse -Filter *.cpp | Where-Object Name -ne 'main.cpp').FullName -o prueba_base
.\prueba_base.exe
```

```bash
g++ -std=c++17 -Wall -Wextra -Isrc pruebas/prueba_base.cpp src/app/*.cpp src/discretas/*.cpp src/dominio/*.cpp -o prueba_base && ./prueba_base
```

Las 53 comprobaciones deben dar `OK` y el programa termina con `Todo bien.`

## Menú

| Opción | Qué hace |
|---|---|
| 1, 2, 3 | Ver usuarios, alojamientos y reservas |
| 4 | Ver los conjuntos U, A, H, C, L, R y sus propiedades |
| 5 | Ver las funciones anf, cat, hue, alo, ane y comprobar ane = anf ∘ alo |
| 6 | Ver las relaciones Publica y SeHospedóCon con sus propiedades |
| 7 | Verificar las reglas de integridad R1 a R6 |
| 8 | Probar los siete conflictos que el sistema evita |
| 9–12 | Registrar usuario, publicar alojamiento, reservar, cambiar estado |
| 0 | Salir |

## Cómo lo hicimos

- Comentamos cada función: qué hace, qué recibe y qué devuelve.
- No usamos `using namespace std`, ni `new` ni `delete`.
- Las operaciones de conjuntos las programamos a mano. `std::vector` lo usamos
  solo para guardar los elementos (el profesor lo permitió); que no haya
  repetidos y que el orden no importe lo controlamos nosotros en `Conjunto`.
- Cada operación aplica el cambio, verifica R1 ∧ … ∧ R6 y, si alguna falla, lo deshace.
