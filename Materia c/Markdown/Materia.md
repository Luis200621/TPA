# Teoría de la Computación, Autómatas y Lenguajes Formales

Este documento reúne de forma estructurada toda la materia del curso, integrando la base teórica de *Teoría de la Computación* (Gonzalo Navarro) con las convenciones, notación y enfoque práctico de programación en C de **Autómatas y Lenguajes Formales** (Universidad de Los Lagos).

---

## Tabla de Contenidos

1. [Alfabetos, Cadenas y Lenguajes](#1-alfabetos-cadenas-y-lenguajes)
2. [Expresiones Regulares (ER)](#2-expresiones-regulares-er)
3. [Autómatas Finitos Deterministas (AFD)](#3-autómatas-finitos-deterministas-afd)
4. [Autómatas Finitos No Deterministas (AFND) y Equivalencias](#4-autómatas-finitos-no-deterministas-afnd-y-equivalencias)
5. [Propiedades, Algoritmos y Límites de los Lenguajes Regulares](#5-propiedades-algoritmos-y-límites-de-los-lenguajes-regulares)
6. [Gramáticas Libres de Contexto (GLC) y Autómatas con Pila (AP)](#6-gramáticas-libres-de-contexto-glc-y-autómatas-con-pila-ap)
7. [Máquinas de Turing (MT), Computabilidad y Complejidad](#7-máquinas-de-turing-mt-computabilidad-y-complejidad)
8. [Guía Rápida de Implementación y Buenas Prácticas en C](#8-guía-rápida-de-implementación-y-buenas-prácticas-en-c)

---

## 1. Alfabetos, Cadenas y Lenguajes

### 1.1 Alfabeto ($\Sigma$)
Un **alfabeto** $\Sigma$ es un conjunto finito y no vacío de símbolos.
* Ejemplos habituales:
  * Binario: $\Sigma = \{0, 1\}$
  * Letras minúsculas: $\Sigma = \{a, b, c\}$
  * Alfabeto estructurado (patentes, horas, correos, IPs): incluye letras, dígitos y separadores explícitos como `:`, `.`, `-`, `@`, `#`.

### 1.2 Cadenas ($w$)
Una **cadena** (o palabra) sobre $\Sigma$ es una secuencia finita de símbolos pertenecientes a $\Sigma$.
* **Cadena vacía ($\varepsilon$):** cadena de longitud cero ($|\varepsilon| = 0$).
* **Longitud ($|w|$):** número de símbolos de $w$. Por ejemplo, $|10110| = 5$.
* **Concatenación ($uv$):** yuxtaposición de los símbolos de $u$ seguidos de los de $v$.
  * Elemento neutro: $\varepsilon w = w \varepsilon = w$.
  * Es asociativa: $(uv)w = u(vw)$, pero en general no es conmutativa ($uv \ne vu$).
* **Potencia de una cadena ($w^n$):**
  * $w^0 = \varepsilon$
  * $w^n = w \cdot w^{n-1}$ para todo $n \ge 1$.
* **Prefijos, sufijos y subcadenas:** si $w = xyz$ con $x, y, z \in \Sigma^*$, entonces:
  * $x$ es **prefijo** de $w$ (propio si $x \ne w$).
  * $z$ es **sufijo** de $w$ (propio si $z \ne w$).
  * $y$ es **subcadena** de $w$.
* **Reverso ($w^R$):** cadena escrita en orden inverso; si $w = a_1 a_2 \dots a_n$, entonces $w^R = a_n \dots a_2 a_1$ y $\varepsilon^R = \varepsilon$.

### 1.3 Lenguajes ($L$)
Un **lenguaje** $L$ sobre $\Sigma$ es cualquier subconjunto de $\Sigma^*$, es decir, $L \subseteq \Sigma^*$.
* **$\Sigma^*$ (Clausura de Kleene del alfabeto):** conjunto de todas las cadenas finitas sobre $\Sigma$, incluyendo $\varepsilon$.
* **$\Sigma^+$ (Clausura positiva del alfabeto):** conjunto de todas las cadenas no vacías sobre $\Sigma$, donde $\Sigma^+ = \Sigma^* \setminus \{\varepsilon\}$.

#### Operaciones sobre lenguajes
Dados dos lenguajes $A, B \subseteq \Sigma^*$:
1. **Unión:** $A \cup B = \{w \mid w \in A \text{ o } w \in B\}$
2. **Intersección:** $A \cap B = \{w \mid w \in A \text{ y } w \in B\}$
3. **Diferencia:** $A \setminus B = \{w \mid w \in A \text{ y } w \notin B\}$
4. **Complemento:** $\overline{A} = \Sigma^* \setminus A$
5. **Concatenación:** $AB = \{xy \mid x \in A \text{ y } y \in B\}$
6. **Potencia:** $L^0 = \{\varepsilon\}$, $L^n = L \cdot L^{n-1}$ ($n \ge 1$)
7. **Clausura de Kleene ($L^*$):** $L^* = \bigcup_{n=0}^{\infty} L^n = \{\varepsilon\} \cup L \cup L^2 \cup L^3 \cup \dots$
8. **Clausura positiva ($L^+$):** $L^+ = \bigcup_{n=1}^{\infty} L^n = L \cdot L^*$

---

## 2. Expresiones Regulares (ER)

Las **expresiones regulares** permiten describir de forma declarativa y compacta la familia de los **lenguajes regulares**.

### 2.1 Definición inductiva
Dado un alfabeto $\Sigma$:
* **Casos base:**
  * $\emptyset$ es una ER que denota el lenguaje vacío $\{\}$.
  * $\varepsilon$ es una ER que denota $\{\varepsilon\}$.
  * Para cada $a \in \Sigma$, $a$ es una ER que denota $\{a\}$.
* **Paso inductivo:** si $R$ y $S$ son ER que denotan $L(R)$ y $L(S)$ respectivamente:
  * **Unión:** $(R + S)$ (o $(R \mid S)$) denota $L(R) \cup L(S)$.
  * **Concatenación:** $(R \cdot S)$ o $(RS)$ denota $L(R)L(S)$.
  * **Clausura de Kleene:** $(R^*)$ denota $(L(R))^*$.
  * **Clausura positiva (notación extendida):** $(R^+)$ denota $L(R)(L(R))^*$.

### 2.2 Precedencia de operadores (de mayor a menor)
1. **Paréntesis:** `( )`
2. **Repetición unaria:** `*` (cero o más veces) y `+` postfijo (una o más veces)
3. **Concatenación:** yuxtaposición implícita
4. **Unión:** `+` binario (o `|`)

### 2.3 Clases auxiliares y convenciones de diseño
* **Clases auxiliares:** facilitan la legibilidad de patrones complejos, por ejemplo:
  * $D := 0 + 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9$
  * $NZ := 1 + 2 + 3 + 4 + 5 + 6 + 7 + 8 + 9$
  * $L := A + B + \dots + Z$
* **Control de bordes y rangos:**
  * Distinguir siempre entre `*` (permite longitud 0) y `+` (exige longitud $\ge 1$).
  * Evitar ceros a la izquierda no significativos salvo que el formato lo exija (por ejemplo, horas `00:00`–`23:59` o octetos IPv4 `0`–`255`).
  * Validar tanto **corrección** (toda cadena generada pertenece al lenguaje objetivo) como **completitud** (toda cadena válida del lenguaje puede ser generada por la ER).

---

## 3. Autómatas Finitos Deterministas (AFD)

Un **AFD** modela una máquina de estados finitos que lee una cadena de izquierda a derecha y decide determinísticamente si pertenece al lenguaje.

### 3.1 Definición formal
Un AFD es una 5-tupla $M = (Q, \Sigma, \delta, q_0, F)$ donde:
* **$Q$:** conjunto finito de estados.
* **$\Sigma$:** alfabeto de entrada.
* **$\delta: Q \times \Sigma \to Q$:** función de transición total (para cada par estado-símbolo existe exactamente un estado destino).
* **$q_0 \in Q$:** estado inicial.
* **$F \subseteq Q$:** conjunto de estados de aceptación.

### 3.2 Función de transición extendida ($\hat{\delta}$) y aceptación
* $\hat{\delta}(q, \varepsilon) = q$
* $\hat{\delta}(q, wa) = \delta(\hat{\delta}(q, w), a)$ para todo $w \in \Sigma^*$ y $a \in \Sigma$.
* **Criterio de aceptación:** $M$ acepta $w$ si y solo si $\hat{\delta}(q_0, w) \in F$.
* **Lenguaje reconocido:** $L(M) = \{w \in \Sigma^* \mid \hat{\delta}(q_0, w) \in F\}$.

### 3.3 Estado pozo (Trap / Dead State)
Cuando una cadena incumple una regla irreversible (por ejemplo, un símbolo fuera de orden), la transición conduce a un **estado pozo** $q_{\text{error}} \notin F$ tal que $\delta(q_{\text{error}}, a) = q_{\text{error}}$ para todo $a \in \Sigma$.

---

## 4. Autómatas Finitos No Deterministas (AFND) y Equivalencias

### 4.1 Definición formal de AFND
Un AFND (con $\varepsilon$-transiciones) es una 5-tupla $N = (Q, \Sigma, \delta, q_0, F)$ donde:
* $\delta: Q \times (\Sigma \cup \{\varepsilon\}) \to \mathcal{P}(Q)$ devuelve un **subconjunto** de estados (posiblemente $\emptyset$).
* **$\varepsilon$-clausura ($\varepsilon\text{-clausura}(S)$):** conjunto de todos los estados alcanzables desde algún estado en $S \subseteq Q$ siguiendo cero o más transiciones $\varepsilon$.
* **Aceptación:** $N$ acepta $w$ si existe **al menos un** camino válido etiquetado con $w$ desde $q_0$ hasta algún estado en $F$.

### 4.2 Teorema de Equivalencia (Kleene / Rabin-Scott)
Los siguientes tres formalismos tienen exactamente el **mismo poder expresivo** y caracterizan la clase de los **Lenguajes Regulares**:

$$\text{Expresión Regular (ER)} \iff \text{AFND (con o sin }\varepsilon\text{)} \iff \text{AFD}$$

1. **ER $\to$ AFND (Construcción de Thompson):** construye autómatas elementales para $\varepsilon$ y $a \in \Sigma$, y los compone recursivamente mediante unión, concatenación y clausura de Kleene usando $\varepsilon$-transiciones.
2. **AFND $\to$ AFD (Construcción de subconjuntos):** cada estado del AFD representa un subconjunto $S \subseteq Q_{\text{AFND}}$:
   * Estado inicial del AFD: $S_0 = \varepsilon\text{-clausura}(\{q_0\})$.
   * Transición: $\delta_{\text{AFD}}(S, a) = \varepsilon\text{-clausura}\left(\bigcup_{q \in S} \delta_{\text{AFND}}(q, a)\right)$.
   * Estados finales: $F_{\text{AFD}} = \{S \subseteq Q_{\text{AFND}} \mid S \cap F_{\text{AFND}} \ne \emptyset\}$.
3. **AFD $\to$ ER:** mediante eliminación progresiva de estados (construyendo un autómata generalizado GNFA) o resolviendo el sistema lineal de ecuaciones de lenguajes mediante el **Lema de Arden** ($X = AX + B \implies X = A^*B$ si $\varepsilon \notin L(A)$).

---

## 5. Propiedades, Algoritmos y Límites de los Lenguajes Regulares

### 5.1 Propiedades de clausura
Si $L_1$ y $L_2$ son lenguajes regulares, también son regulares:
* **Unión:** $L_1 \cup L_2$
* **Concatenación:** $L_1 L_2$
* **Clausura de Kleene y positiva:** $L_1^*$, $L_1^+$
* **Complemento:** $\overline{L_1}$ (se obtiene tomando un AFD completo para $L_1$ e invirtiendo sus estados finales: $F' = Q \setminus F$).
* **Intersección:** $L_1 \cap L_2$ (mediante el **producto cartesiano** de dos AFD $M_1 \times M_2$, con $Q = Q_1 \times Q_2$, $\delta((p, q), a) = (\delta_1(p, a), \delta_2(q, a))$ y $F = F_1 \times F_2$, o bien por De Morgan: $\overline{\overline{L_1} \cup \overline{L_2}}$).
* **Diferencia:** $L_1 \setminus L_2 = L_1 \cap \overline{L_2}$.
* **Reverso:** $L_1^R$.

### 5.2 Algoritmos de decisión y minimización
Dado un AFD $M = (Q, \Sigma, \delta, q_0, F)$:
* **Problema del vacío ($L(M) = \emptyset$):** decidible en $O(|Q| + |\delta|)$ mediante búsqueda en grafo (BFS/DFS) verificando si algún estado de $F$ es alcanzable desde $q_0$.
* **Problema de finitud ($|L(M)| < \infty$):** decidible detectando si existe algún ciclo dirigido en el camino entre $q_0$ y algún estado de $F$.
* **Equivalencia ($L(M_1) = L(M_2)$):** decidible verificando si la diferencia simétrica $(L(M_1) \setminus L(M_2)) \cup (L(M_2) \setminus L(M_1))$ es vacía.
* **Minimización de AFD (Teorema de Myhill-Nerode / Algoritmo de Hopcroft):** todo lenguaje regular admite un **único AFD mínimo** (salvo isomorfismo), obtenido eliminando estados inalcanzables y fusionando estados indistinguibles.

### 5.3 Lema del Bombeo para Lenguajes Regulares
Si $L$ es un lenguaje regular, entonces existe una constante $p \ge 1$ (**longitud de bombeo**) tal que toda cadena $w \in L$ con $|w| \ge p$ puede descomponerse como $w = xyz$ cumpliendo:
1. $|xy| \le p$
2. $|y| \ge 1$ (es decir, $y \ne \varepsilon$)
3. Para todo $i \ge 0$, la cadena $xy^i z \in L$.

* **Uso:** se emplea por contradicción para demostrar que un lenguaje **no es regular** (por ejemplo, $L = \{0^n 1^n \mid n \ge 0\}$, palíndromos o paréntesis balanceados).

---

## 6. Gramáticas Libres de Contexto (GLC) y Autómatas con Pila (AP)

### 6.1 Gramáticas Libres de Contexto (GLC)
Una GLC es una 4-tupla $G = (V, \Sigma, R, S)$ donde:
* **$V$:** conjunto finito de variables (símbolos no terminales).
* **$\Sigma$:** conjunto finito de símbolos terminales ($V \cap \Sigma = \emptyset$).
* **$R \subseteq V \times (V \cup \Sigma)^*$:** conjunto finito de reglas de producción de la forma $A \to \alpha$.
* **$S \in V$:** símbolo inicial.

#### Derivaciones, árboles y ambigüedad
* **Derivación:** reemplazo sucesivo de variables usando reglas de $R$ ($S \Rightarrow^* w$). Puede ser **más a la izquierda** o **más a la derecha**.
* **Árbol de sintaxis (parse tree):** representación jerárquica de una derivación independiente del orden de expansión.
* **Ambigüedad:** una gramática $G$ es ambigua si existe al menos una cadena $w \in L(G)$ con dos o más árboles de sintaxis distintos.
* **Forma Normal de Chomsky (FNC):** toda GLC sin $\varepsilon$ puede transformarse en otra equivalente cuyas reglas son únicamente de la forma $A \to BC$ o $A \to a$ (con $B, C \in V$ y $a \in \Sigma$), base del algoritmo de parsing **CYK** en $O(n^3)$.

### 6.2 Autómatas con Pila (AP / PDA)
Un **Autómata con Pila** extiende a un AFND incorporando una memoria auxiliar **LIFO** (*Last-In, First-Out*) de capacidad ilimitada.
* Formalmente: $P = (Q, \Sigma, \Gamma, \delta, q_0, Z_0, F)$, donde $\Gamma$ es el alfabeto de la pila y $Z_0 \in \Gamma$ el símbolo inicial de pila.
* En cada transición $\delta(q, a, X) \ni (p, \gamma)$, el autómata lee $a \in \Sigma \cup \{\varepsilon\}$, desapila $X \in \Gamma$ y apila la cadena $\gamma \in \Gamma^*$.
* **Equivalencia:** un lenguaje es generado por una GLC **si y solo si** es reconocido por un Autómata con Pila no determinista ($\text{GLC} \iff \text{AP}$).
* A diferencia de los autómatas finitos, los **AP deterministas (APD)** son estrictamente menos expresivos que los AP no deterministas (por ejemplo, los palíndromos de longitud par sin marcador central requieren no determinismo).

### 6.3 Lema del Bombeo para Lenguajes Libres de Contexto
Si $L$ es libre de contexto, existe $p \ge 1$ tal que toda $w \in L$ con $|w| \ge p$ se escribe como $w = uvxyz$ cumpliendo:
1. $|vxy| \le p$
2. $|vy| \ge 1$
3. Para todo $i \ge 0$, $u v^i x y^i z \in L$.

* **Clausura:** los LLC son cerrados bajo unión, concatenación y clausura de Kleene, pero **no** son cerrados bajo intersección ni complemento (ejemplo clásico: $L = \{a^n b^n c^n \mid n \ge 1\}$ no es libre de contexto).

---

## 7. Máquinas de Turing (MT), Computabilidad y Complejidad

### 7.1 Máquina de Turing (MT)
Una **Máquina de Turing** posee una unidad de control finita y una **cinta infinita** de lectura y escritura con un cabezal que puede desplazarse hacia la izquierda (`L`) o hacia la derecha (`R`).

Formalmente: $M = (Q, \Sigma, \Gamma, \delta, q_0, q_{\text{accept}}, q_{\text{reject}})$ donde:
* $\Sigma \subsetneq \Gamma$ y existe un símbolo blanco $\sqcup \in \Gamma \setminus \Sigma$.
* $\delta: Q \times \Gamma \to Q \times \Gamma \times \{L, R\}$.
* Ante una entrada $w$, $M$ puede **aceptar** ($q_{\text{accept}}$), **rechazar** ($q_{\text{reject}}$) o **no detenerse nunca** (entrar en bucle infinito).

### 7.2 Decidibilidad, Tesis de Church-Turing e Indecidibilidad
* **Lenguaje Turing-reconocible (recursivamente enumerable):** existe una MT que acepta toda cadena en $L$ (aunque puede ciclar si $w \notin L$).
* **Lenguaje Turing-decidible (recursivo):** existe una MT (**decisor**) que siempre se detiene y acepta si $w \in L$ o rechaza si $w \notin L$.
* **Tesis de Church-Turing:** toda función efectivamente computable por un algoritmo intuitivo es computable por una Máquina de Turing (y viceversa).
* **Máquina Universal de Turing ($U$):** recibe la codificación $\langle M, w \rangle$ de una MT $M$ y una entrada $w$, y simula su ejecución (fundamento teórico del computador de programa almacenado).
* **Problema de la Detención (*Halting Problem*, $A_{\text{TM}}$):** determinar si una MT arbitraria $M$ acepta (o se detiene sobre) una entrada $w$ es **indecidible** (demostrable por diagonalización o reducción desde otro problema indecidible).

### 7.3 Introducción a la Complejidad Computacional ($\mathbf{P}$, $\mathbf{NP}$, $\mathbf{NP}$-completitud)
* **Clase $\mathbf{P}$:** problemas de decisión resolubles por una MT determinista en **tiempo polinomial** $O(n^k)$ respecto al tamaño de la entrada $n$.
* **Clase $\mathbf{NP}$:** problemas de decisión cuyas soluciones candidatas (**certificados**) pueden **verificarse** en tiempo polinomial por una MT determinista (equivalentemente, resolubles en tiempo polinomial por una MT no determinista). Se sabe que $\mathbf{P} \subseteq \mathbf{NP}$, pero si $\mathbf{P} = \mathbf{NP}$ sigue siendo el principal problema abierto de la informática teórica.
* **Reducción polinomial ($A \le_p B$):** existe una función computable en tiempo polinomial $f$ tal que $w \in A \iff f(w) \in B$.
* **$\mathbf{NP}$-completo:** un lenguaje $B$ es $\mathbf{NP}$-completo si $B \in \mathbf{NP}$ y para todo $A \in \mathbf{NP}$ se cumple $A \le_p B$ (ejemplos: `SAT`, `3-SAT`, `CLIQUE`, `VERTEX-COVER`, `HAMPATH`).

---

## 8. Guía Rápida de Implementación y Buenas Prácticas en C

En el contexto práctico del curso (compilación en Linux/WSL2 con `gcc`), cada modelo formal se traduce a estructuras de datos concretas y seguras:

| Modelo Formal | Representación en C | Patrón de Implementación |
| :--- | :--- | :--- |
| **Cadena $w \in \Sigma^*$** | `char w[N]` / `const char *p` | Terminada en `'\0'`. Longitud formal: `strlen(w)`. Recorrido con puntero: `for (const char *p = w; *p != '\0'; p++)`. |
| **AFD** | Matriz `int delta[Q][SIGMA]` y `bool F[Q]` | Estado inicial `int q = 0;`. En cada paso `q = delta[q][idx(*p)];`. Al final retorna `F[q]`. |
| **AFND** | Máscaras de bits `uint32_t` / `uint64_t` | Cada bit $i$ representa si el estado $q_i$ está activo. Unión con `|`, intersección con `&` y $\varepsilon$-clausura iterativa. |
| **Autómata con Pila** | `struct Pila` con arreglo `datos[]` y `int tope` | Operaciones `push`, `pop` y `peek` verificando desbordamiento (`tope + 1 >= MAX`) y pila vacía (`tope < 0`). |
| **Máquina de Turing** | Arreglo `char cinta[MAX]` e índice `int cabezal` | Inicializada con símbolo blanco `'_'`, límites verificados en cada paso y cota máxima de pasos para evitar bucles infinitos. |

### Comandos estándar de compilación y depuración
```bash
# Compilación con advertencias estrictas, símbolos de depuración y AddressSanitizer
gcc -Wall -Wextra -g -fsanitize=address programa.c -o programa

# Ejecución
./programa
```