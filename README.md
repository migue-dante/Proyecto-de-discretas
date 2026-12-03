# Proyecto final de Matemáticas Discretas I: modelo de Airbnb

Modelamos formalmente un sistema de publicación y reserva de alojamientos
inspirado en Airbnb usando **conjuntos, relaciones, funciones y lógica de
primer orden**, y lo acompañamos con una **simulación en C++** para
interactuar con el sistema.

La entrega tiene dos partes:

1. **Informe en PDF** con el modelo matemático, el ejemplo con datos y las conclusiones (carpeta [`informe/`](informe/)).
2. **Programa** que simula el sistema (carpeta [`src/`](src/)), con los datos de ejemplo en [`datos/`](datos/).

## Estructura

```
.
├── informe/          # Informe (LaTeX o el archivo que exporten a PDF)
├── datos/            # Datos del ejemplo del modelo
├── src/
│   ├── dominio/      # Entidad, Usuario, Categoria, Alojamiento, Reserva
│   ├── app/          # Resultado, Plataforma (operaciones y reglas), DatosEjemplo, Menu
│   ├── discretas/    # Conjunto, Relacion, Funcion (nivel b)
│   └── main.cpp      # Crea el menú y lo ejecuta
├── docs/plan.md      # Plan, reparto y cronograma
└── .vscode/          # Tarea de compilación (Ctrl+Shift+B)
```

## Normas del enunciado que afectan el código

- Grupo de **cuatro** integrantes (autorizado por el profesor por correo).
- **Todos** los archivos llevan este encabezado:

  ```cpp
  // Integrante1: PrimerNombre SegundoApellido – código1
  // Integrante2: PrimerNombre SegundoApellido – código2
  // Integrante3: PrimerNombre SegundoApellido – código3
  // Integrante4: PrimerNombre SegundoApellido – código4
  // Docente: Luis Germán Toro Pareja
  // Número de grupo:
  // Proyecto Final
  ```

- Cada función con sus comentarios.
- Sin `new` ni `delete`.
- Se puede usar IA como apoyo (el profesor lo permite), pero **cada integrante debe poder sustentar y explicar** todo el código que entregue. No se permite copiar código de compañeros ni de otros grupos.
- No se permiten librerías que resuelvan el ejercicio completo.

## Cómo compilar y ejecutar

Se necesita `g++` con C++17 (MinGW en Windows, o `g++` en Linux/Mac).

- **VS Code:** abre la carpeta del repo y presiona **Ctrl+Shift+B**.
- **PowerShell (Windows)**, desde la raíz del repo:

  ```powershell
  g++ -std=c++17 -Wall -Wextra -Isrc (Get-ChildItem src -Recurse -Filter *.cpp).FullName -o airbnb
  .\airbnb.exe
  ```

- **Linux/Mac o Git Bash:**

  ```bash
  g++ -std=c++17 -Wall -Wextra -Isrc src/*.cpp src/*/*.cpp -o airbnb && ./airbnb
  ```

**Pruebas** (`pruebas/prueba_base.cpp`, todos los `.cpp` menos `main.cpp`):

```powershell
g++ -std=c++17 -Wall -Wextra -Isrc pruebas\prueba_base.cpp (Get-ChildItem src -Recurse -Filter *.cpp | Where-Object Name -ne 'main.cpp').FullName -o prueba_base
.\prueba_base.exe
```

## Cómo trabajamos con Git

- `main` siempre compila. **Nadie sube directo a `main`.**
- Una rama por tarea, en minúsculas y con guiones:

| Tipo | Formato | Ejemplo |
|---|---|---|
| Código | `feature/<parte>-<descripcion>` | `feature/reglas-no-auto-reserva` |
| Corrección | `fix/<parte>-<descripcion>` | `fix/dominio-precio` |
| Informe | `informe/<seccion>` | `informe/formulas-logicas` |

```bash
git checkout main
git pull
git checkout -b feature/dominio-usuarios
# ... trabajas, compilas, pruebas ...
git add .
git commit -m "dominio: agrega registro de usuarios"
git push -u origin feature/dominio-usuarios
```

Luego abre un **Pull Request** hacia `main` y pide que otro integrante lo revise antes de unirlo.

## Reparto

Ver [`docs/plan.md`](docs/plan.md).
