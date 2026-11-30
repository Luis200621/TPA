# Guía Rápida: Previsualización de Markdown y Cheat Sheet de C en WSL2

Este documento reúne los atajos de teclado para visualizar archivos `.md` correctamente y una referencia rápida con los comandos esenciales de **WSL2 / Ubuntu**, **compilación con `gcc`**, **depuración** y **sintaxis de C** para el curso de Autómatas y Lenguajes Formales.

## 1. Combinación de teclas para ver bien el Markdown

Si abres el archivo `teoria_automatas_completo.md` en **Visual Studio Code** (en Windows o conectado a WSL con *Remote - WSL*):

| Acción | Atajo de Teclado (Windows / Linux) | Descripción |
| :--- | :--- | :--- |
| **Abrir vista previa al lado** | `Ctrl + K` y luego `V` | Abre el documento renderizado en una pestaña dividida a la derecha mientras editas a la izquierda. |
| **Alternar vista previa en la misma pestaña** | `Ctrl + Shift + V` | Cambia entre el código fuente `.md` y la vista renderizada con fórmulas $\LaTeX$ y tablas. |
| **Paleta de comandos (si falla el atajo)** | `Ctrl + Shift + P` | Escribe `Markdown: Open Preview to the Side` y presiona `Enter`. |

> **Nota:** Para que las fórmulas matemáticas (`$...$` y `$$...$$`) se vean renderizadas en VS Code, basta con el visor nativo moderno de VS Code o la extensión **Markdown Preview Enhanced** (`Ctrl + K` luego `V`).

## 2. Comandos Esenciales en WSL2 (Ubuntu)

### 2.1 Navegación y gestión de archivos

```bash
pwd                     # Muestra la ruta actual (ej. /home/usuario/automatas)
ls -la                  # Lista todos los archivos (incluidos ocultos) con permisos y tamaño
cd ~/automatas          # Entra a la carpeta de trabajo del curso
cd ..                   # Sube un directorio
mkdir -p guia2/ej1      # Crea carpetas anidadas si no existen
cp origen.c copia.c     # Copia un archivo
mv viejo.c nuevo.c      # Renombra o mueve un archivo
rm archivo.o            # Elimina un archivo (usar con cuidado)
cat archivo.c           # Muestra el contenido completo de un archivo en consola
code .                  # Abre Visual Studio Code en la carpeta actual de WSL
```

### 2.2 Flujo rápido de Git y GitHub

```bash
git status                                  # Revisa archivos modificados o sin seguimiento
git checkout -b estudiante/nombre-apellido  # Crea y cambia a tu rama de trabajo
git add .                                   # Prepara todos los cambios para commit
git commit -m "Implementa ejercicio en C"   # Guarda los cambios en el historial local
git push -u origin estudiante/nombre-apellido # Sube tu rama al repositorio remoto
```

## 3. Compilación, Ejecución y Depuración en C (`gcc`, `make`, sanitizers)

### 3.1 Comandos de compilación con `gcc`

```bash
# Compilación estándar recomendada para el curso (advertencias + símbolos debug + AddressSanitizer)
gcc -Wall -Wextra -g -fsanitize=address programa.c -o programa

# Compilación incluyendo la biblioteca matemática (<math.h>, ej. pow, sqrt)
gcc -Wall -Wextra -g programa.c -o programa -lm

# Ver las etapas de compilación por separado:
gcc -E programa.c -o programa.i   # 1. Preprocesamiento (expande #include y #define)
gcc -S programa.c -o programa.s   # 2. Compilación a ensamblador
gcc -c programa.c -o programa.o   # 3. Ensamblado a código objeto
```

### 3.2 Ejecución y pruebas automatizadas

```bash
./programa                        # Ejecuta el binario compilado
echo "101101" | ./programa        # Envía una cadena directamente por entrada estándar (stdin)
./programa < pruebas.txt          # Redirige múltiples casos de prueba desde un archivo
echo $?                           # Muestra el código de retorno (0 = éxito, distinto de 0 = error)
make                              # Compila según las reglas definidas en el Makefile
make probar                       # Ejecuta la batería de pruebas definida en el Makefile
```

### 3.3 Detección de errores de memoria y depuración

```bash
# AddressSanitizer + UndefinedBehaviorSanitizer (detecta desbordes de arreglo, punteros NULL, etc.)
gcc -Wall -Wextra -g -fsanitize=address,undefined programa.c -o programa
./programa

# Depuración paso a paso con GDB
gdb ./programa
# Dentro de gdb: break main | run | next | step | print variable | quit
```

## 4. Cheat Sheet de C Aplicado a Autómatas y Cadenas

### 4.1 Tipos de datos y especificadores de `printf`

| Tipo en C | Uso habitual en Autómatas | Especificador `printf` |
| :--- | :--- | :--- |
| `char` | Un símbolo del alfabeto $\Sigma$ (ej. `'0'`, `'a'`, `'\0'`) | `%c` (carácter) / `%d` (código ASCII) |
| `int` | Identificador de estado $q$, índices, contadores | `%d` |
| `size_t` | Longitud de cadenas (`strlen`) y tamaños (`sizeof`) | `%zu` |
| `bool` (`<stdbool.h>`) | Estados de aceptación `F[q]`, validación (`true`/`false`) | `%s` con `b ? "true" : "false"` |
| `uint32_t` / `uint64_t` (`<stdint.h>`) | Máscaras de bits para conjuntos de estados en AFND | `0x%x` / `%u` |
| `const char *` | Puntero de lectura sobre una cadena $w \in \Sigma^*$ | `%s` |

### 4.2 Manipulación segura de cadenas (`<string.h>`)

```c
#include <stdio.h>
#include <string.h>

char w[128];

// 1. Lectura segura desde teclado / stdin
if (fgets(w, sizeof(w), stdin) != NULL) {
    // 2. Eliminar el salto de línea '\n' final si existe
    size_t len = strlen(w);
    if (len > 0 && w[len - 1] == '\n') {
        w[len - 1] = '\0';
    }
}

// 3. Operaciones frecuentes sobre cadenas:
size_t largo = strlen(w);               // Longitud |w| (NO cuenta '\0')
int iguales = (strcmp(w, "0101") == 0); // Comparación exacta (0 significa iguales)
char copia[128];
snprintf(copia, sizeof(copia), "%s", w); // Copia segura evitando desbordamiento de búfer
```

### 4.3 Punteros y aritmética de caracteres (ASCII)

```c
// Conversión de carácter dígito a entero (ej. '7' -> 7)
char c = '7';
if (c >= '0' && c <= '9') {
    int digito = c - '0';
}

// Recorrido de cadena estilo autómata con puntero
for (const char *p = w; *p != '\0'; p++) {
    // *p es el símbolo actual; (p - w) es la posición actual (índice)
}
```

### 4.4 Operaciones de bits para AFND (`<stdint.h>`)

```c
uint32_t estados = 0U;          // Conjunto vacío {}
estados |= (1U << q);           // Agregar estado q al conjunto: S = S U {q}
estados &= ~(1U << q);          // Quitar estado q del conjunto: S = S \ {q}
bool esta = (estados & (1U << q)) != 0; // Verificar pertenencia: q in S
uint32_t inter = A & B;         // Intersección de conjuntos: A n B
uint32_t union_ab = A | B;      // Unión de conjuntos: A U B
```