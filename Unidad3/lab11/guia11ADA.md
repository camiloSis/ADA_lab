# GUÍA DE LABORATORIO

## INFORMACIÓN BÁSICA

| Campo | Información |
|---|---|
| Universidad | Universidad Nacional de San Agustín |
| Facultad | Facultad de Ingeniería de Producción y Servicios |
| Escuela | Escuela Profesional de Ingeniería de Sistemas |
| Asignatura | Análisis y Diseño de Algoritmos |
| Título de la práctica | Backtracking y Ramificación y Poda (Branch and Bound) |
| Número de práctica | 11 |
| Año lectivo | 2026-B |
| Semestre | IV (cuarto) |
| Tipo de práctica | Individual (X) / Grupal |
| Fecha de inicio | 26/11/2026 |
| Fecha de fin | 30/11/2026 |
| Duración | 2 horas |
| Máximo de estudiantes | — |
| Recursos | Un computador; material del curso; bibliografía del curso. |
| Docente | Mg. Roxana Evelyn Limache Calatayud |

### Objetivos

- Comprender el paradigma de backtracking para explorar espacios de soluciones con poda.
- Implementar backtracking para resolver el problema de las N-Reinas.
- Comprender Branch and Bound (ramificación y poda) como extensión de backtracking a problemas de optimización.
- Aplicar Branch and Bound a la mochila 0/1 y comparar su eficiencia frente a fuerza bruta.

### Temas

- Backtracking: definición y estructura general.
- El problema de las N-Reinas.
- Ramificación y poda (Branch and Bound).
- Aplicación a la mochila 0/1.

### Competencias

- C.a. Capacidad de análisis de problemas computacionales.
- C.b. Diseño de soluciones algorítmicas eficientes.
- C.c. Validación y verificación de algoritmos.
- C.d. Comunicación técnica y redacción formal.

## Contenido

- [I. Marco conceptual](#i-marco-conceptual)
- [II. Ejercicio/problema resuelto por el docente](#ii-ejercicioproblema-resuelto-por-el-docente)
- [III. Ejercicios/problemas propuestos](#iii-ejerciciosproblemas-propuestos)
- [IV. Cuestionario](#iv-cuestionario)
- [V. Referencias y bibliografía recomendadas](#v-referencias-y-bibliografía-recomendadas)
- [Técnicas e instrumentos de evaluación](#técnicas-e-instrumentos-de-evaluación)
- [Criterios de evaluación](#criterios-de-evaluación)

# I. MARCO CONCEPTUAL

En los Laboratorios 9 y 10 vimos métodos que encuentran buenas soluciones sin garantizar la mejor. En este laboratorio volvemos a los métodos exactos (que sí garantizan el óptimo), pero con una idea inteligente para no revisar todo: descartar ramas completas que no pueden llevar a una solución válida o mejor. Veremos Backtracking con el problema de las N-Reinas, y Branch and Bound (Ramificación y Poda) con la mochila 0/1.

## 1. Backtracking: probar y retroceder cuando no hay salida

Backtracking (retroceso) construye la solución paso a paso, probando una opción en cada paso. Si en algún momento ya se sabe que esa opción no puede llevar a una solución, se retrocede al paso anterior y se prueba otra. Es como recorrer un laberinto: al topar con una pared no se sigue empujando; se regresa a la última bifurcación y se toma otro camino.

### Tabla 1. Fuerza bruta frente a backtracking

| Aspecto | Fuerza bruta | Backtracking |
|---|---|---|
| Idea | Armar todas las combinaciones completas y recién entonces revisarlas | Revisar cada decisión apenas se toma y retroceder si ya no sirve |
| Con una opción mala | La sigue hasta el final | La descarta al instante («poda») |
| Resultado | Exacto | Exacto (el mismo resultado, con mucho menos trabajo) |
| Analogía del laberinto | Recorrer todos los caminos hasta el final | Regresar apenas se llega a una pared |

Ejemplo: las N-Reinas. Hay que colocar N reinas en un tablero de N×N para que ninguna ataque a otra (ni en la misma fila, ni en la misma columna, ni en la misma diagonal). Backtracking coloca una reina por fila: si una casilla queda atacada por una reina anterior, esa casilla se descarta. La Tabla 2 y la Figura 1 muestran, paso a paso, cómo se encuentra la primera solución del tablero de 4×4.

### Tabla 2. Pasos de backtracking para 4-Reinas

| Paso | Decisión | Qué ocurre |
|---:|---|---|
| 1 | Seguir a la fila 1 | Reina en la fila 0, columna 0 |
| 2 | Seguir a la fila 2 | Fila 1: columnas 0 y 1 atacadas; se elige la columna 2 |
| 3 | Retroceder a la fila 1 | Fila 2: las 4 casillas están atacadas |
| 4 | Seguir a la fila 2 | Fila 1: se prueba la columna 3 |
| 5 | Seguir a la fila 3 | Fila 2: solo la columna 1 es segura |
| 6 | Retroceder hasta la fila 0 | Fila 3: las 4 casillas están atacadas |
| 7 | — | Fila 0: ahora columna 1; luego filas 1, 2 y 3 en las columnas 3, 0 y 2 |
| 8 | Solución: columnas 1, 3, 0, 2 | Las 4 reinas colocadas sin ataques |

Figura 1. Búsqueda de la primera solución de 4-Reinas: las casillas con ✗ están atacadas y se descartan; al no quedar casillas, se retrocede.

## 2. El árbol de decisiones y la poda

Todas las decisiones posibles forman un árbol: cada nivel es una fila del tablero y cada rama es una columna elegida. Backtracking solo explora las ramas válidas y poda las demás. La Figura 2 muestra el árbol completo de 4-Reinas: de las 256 combinaciones posibles (4⁴) solo se exploran 17 colocaciones válidas, y se encuentran las 2 soluciones.

Figura 2. Árbol completo de 4-Reinas: ✗ marca un callejón sin salida y ✓ una solución.

¿Qué pasa cuando el tablero crece? La Figura 3 y la Tabla 3 comparan, para n de 4 a 10, los nodos que explora backtracking con las combinaciones que habría que revisar sin ningún descarte.

Figura 3. Backtracking explora muchísimos menos casos que las n^n combinaciones; la escala vertical es logarítmica.

### Tabla 3. N-Reinas: soluciones y nodos explorados

Un nodo es una colocación válida, incluido el inicio.

| n (tamaño) | Soluciones | Nodos explorados (backtracking) | Combinaciones n^n (sin descartar) |
|---:|---:|---:|---:|
| 4 | 2 | 17 | 256 |
| 5 | 10 | 54 | 3 125 |
| 6 | 4 | 153 | 46 656 |
| 7 | 40 | 552 | 823 543 |
| 8 | 92 | 2 057 | 16 777 216 |
| 9 | 352 | 8 394 | 387 420 489 |
| 10 | 724 | 35 539 | 10 000 000 000 |

Cuidado con el conteo: en el ejercicio resuelto, el programa de 8-Reinas llama 15 720 veces a esSegura (revisa 15 720 casillas); esas revisiones corresponden a los 2 057 nodos de la tabla (cada nodo revisa hasta 8 casillas).

## 3. Ramificación y poda (Branch and Bound)

Backtracking descarta lo que no es válido. Pero en los problemas de optimización (como la mochila) casi todo es válido; lo que importa es descartar lo que no puede ser mejor que lo ya encontrado. Branch and Bound hace tres cosas:

- **Ramificar (branch):** dividir el problema en dos casos, por ejemplo «llevar el artículo» y «no llevarlo».
- **Acotar (bound):** calcular una cota, es decir, lo máximo (optimista) que se podría lograr desde ese punto. Para la mochila, se permite llevar fracciones de artículos.
- **Podar (prune):** si la cota no supera el mejor valor que ya tenemos, se descarta la rama completa, porque ni en el mejor de los casos lo superaría.

La cota debe ser una sobreestimación: si fuera menor que lo realmente alcanzable, se podría podar por error una rama que sí tenía el óptimo. Veamos un ejemplo pequeño: 5 artículos y una mochila de capacidad 11, con los artículos ordenados por valor/peso (Tabla 4).

### Tabla 4. Artículos del ejemplo (capacidad de la mochila: 11)

| Artículo | Peso | Valor | Valor / peso |
|---|---:|---:|---:|
| A | 4 | 38 | 9.50 |
| B | 6 | 37 | 6.17 |
| C | 5 | 28 | 5.60 |
| D | 5 | 25 | 5.00 |
| E | 6 | 18 | 3.00 |

### Cómo se calcula una cota

En la raíz (peso 0, valor 0) se llena la mochila con los artículos de mejor valor/peso: A (peso 4) + B (peso 6) = 10, y quedan 1 de capacidad. Se agrega 1/5 del artículo C: 38 + 37 + 28/5 = 80.6. Ninguna combinación real puede superar 80.6. La Figura 4 muestra el árbol que resulta y la Tabla 5 lo describe nodo por nodo.

Figura 4. Árbol de Branch and Bound del ejemplo: solo se exploran 15 de los 63 nodos posibles.

### Tabla 5. Los 15 nodos del árbol de Branch and Bound y qué ocurre en cada uno

| Nodo (decisiones) | Peso | Valor | Cota | Qué ocurre |
|---|---:|---:|---:|---|
| Raíz | 0 | 0 | 80.6 | Se ramifica en A |
| Lleva A | 4 | 38 | 80.6 | Mejor valor = 38 |
| Lleva A, B | 10 | 75 | 80.6 | Mejor valor = 75 |
| Lleva A, B, C | 15 | 103 | — | No cabe (15 > 11) |
| A, B; no C | 10 | 75 | — | Se sigue (80.0 > 75) |
| A, B; no C; D | 15 | 100 | — | No cabe |
| A, B; no C; no D | 10 | 75 | 78.0 | Se sigue (78.0 > 75) |
| A, B; no C, D; E | 16 | 93 | — | No cabe |
| A, B; no C, D, E | 10 | 75 | — | Hoja: no mejora 75 |
| A; no B | 4 | 38 | 76.0 | Se sigue (76.0 > 75) |
| A, C; no B | 9 | 66 | 76.0 | Se sigue |
| A, C, D; no B | 14 | 91 | — | No cabe |
| A, C; no B; no D | 9 | 66 | 72.0 | Podado (72.0 ≤ 75) |
| A; no B; no C | 4 | 38 | 69.0 | Podado (69.0 ≤ 75) |
| No lleva A | 0 | 0 | 65.0 | Podado (65.0 ≤ 75) |

## 4. ¿Cuánto ahorra la poda?

En el ejemplo pequeño se exploraron 15 nodos de 63. La ventaja crece muy rápido con el tamaño. En el ejercicio resuelto (12 artículos, capacidad 45), Branch and Bound encuentra el valor óptimo 115 explorando solo 61 nodos, frente a los 2¹² = 4 096 subconjuntos de la fuerza bruta. La Figura 5 muestra el promedio en 25 casos aleatorios por cada tamaño.

Figura 5. Nodos explorados por Branch and Bound frente a los de la fuerza bruta (escala logarítmica).

Con 30 artículos, la fuerza bruta tendría más de 2 000 millones de nodos y Branch and Bound explora, en promedio, unos 110. Advertencia: la poda depende de los datos; en los peores casos Branch and Bound también puede explorar muchísimos nodos. Pero siempre devuelve el óptimo.

## 5. Comparación: métodos exactos con poda y métodos heurísticos

### Tabla 6. Cuatro formas de enfrentar un problema difícil

| Método | ¿Garantiza el óptimo? | ¿Qué evita revisar? | ¿Cuándo conviene? |
|---|---|---|---|
| Fuerza bruta | Sí | Nada: revisa todo | Problemas muy pequeños |
| Backtracking | Sí | Ramas que ya no son válidas | Problemas de factibilidad (N-Reinas, Sudoku) |
| Branch and Bound | Sí | Ramas que no pueden mejorar lo ya encontrado | Optimización de tamaño mediano (mochila) |
| Heurísticas y metaheurísticas (Labs 9 y 10) | No | Casi todo el espacio de búsqueda | Problemas enormes, donde se acepta una solución muy buena |

## 6. Resumen

### Tabla 7. Las cinco ideas clave del laboratorio

| Idea | En una frase |
|---|---|
| Backtracking | Probar paso a paso y retroceder apenas una opción no puede llevar a una solución válida. |
| Poda | Descartar una rama completa sin explorarla, porque ya se sabe que no sirve. |
| Branch and Bound | Backtracking para optimización: dividir, calcular una cota optimista y podar lo que no pueda mejorar. |
| Cota | Una sobreestimación de lo mejor que se podría lograr desde un nodo; nunca debe quedar por debajo. |
| Exactos frente a heurísticos | Los exactos con poda garantizan el óptimo; los heurísticos no, pero escalan a problemas mucho mayores. |

# II. EJERCICIO/PROBLEMA RESUELTO POR EL DOCENTE

Problema: contar todas las soluciones del problema de las 8-Reinas mediante backtracking, y resolver una instancia de la mochila 0/1 (12 artículos, capacidad 45) mediante Branch and Bound, comparando el número de nodos explorados contra fuerza bruta en ambos casos.

## Backtracking: 8-Reinas

```cpp
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int n;
vector<int> col;      // col[fila] = columna donde esta la reina
int soluciones = 0;

bool esSegura(int fila, int columna) {
    for (int f = 0; f < fila; f++) {
        if (col[f] == columna) return false;
        if (abs(col[f] - columna) == abs(f - fila)) return false;
    }
    return true;
}

void backtrack(int fila) {
    if (fila == n) {
        soluciones++;
        return;
    }
    for (int c = 0; c < n; c++) {
        if (esSegura(fila, c)) {
            col[fila] = c;
            backtrack(fila + 1);
        }
    }
}

int main() {
    n = 8;
    col.assign(n, -1);
    backtrack(0);
    cout << "Soluciones para " << n << "-Reinas: " << soluciones << endl;
    return 0;
}
```

## Branch and Bound: Mochila 0/1

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Item { int peso, valor; double razon; };

int n, capacidad;
vector<Item> items;
int mejor = 0;

double cota(int i, int pesoActual, int valorActual) {
    if (pesoActual > capacidad) return 0;
    double b = valorActual;
    int pesoRestante = capacidad - pesoActual;
    int j = i;
    while (j < n && items[j].peso <= pesoRestante) {
        pesoRestante -= items[j].peso;
        b += items[j].valor;
        j++;
    }
    if (j < n) b += pesoRestante * items[j].razon;
    return b;
}

void ramificar(int i, int pesoActual, int valorActual) {
    if (pesoActual > capacidad) return;
    if (valorActual > mejor) mejor = valorActual;
    if (i == n) return;
    if (cota(i, pesoActual, valorActual) <= mejor) return;   // poda

    ramificar(i + 1, pesoActual + items[i].peso, valorActual + items[i].valor); // incluir
    ramificar(i + 1, pesoActual, valorActual);                                  // excluir
}

int main() {
    vector<int> pesos   = { 12, 3, 2, 13, 6, 5, 5, 4, 13, 3, 12, 13 };
    vector<int> valores = { 22, 7, 23, 18, 6, 5, 7, 11, 12, 21, 24, 5 };
    n = pesos.size();
    capacidad = 45;

    for (int i = 0; i < n; i++)
        items.push_back({ pesos[i], valores[i], (double)valores[i] / pesos[i] });
    sort(items.begin(), items.end(), [](Item a, Item b) { return a.razon > b.razon; });

    ramificar(0, 0, 0);
    cout << "Valor optimo (Branch and Bound): " << mejor << endl;
    return 0;
}
```

El backtracking de 8-Reinas encuentra las 92 soluciones conocidas explorando solo 2 057 nodos (colocaciones válidas); el programa revisa en total 15 720 casillas con esSegura, una fracción mínima de las 8⁸ = 16 777 216 combinaciones posibles sin poda (Figura 3 y Tabla 3). En la mochila, Branch and Bound encuentra el valor óptimo 115 explorando apenas 61 nodos, frente a los 2¹² = 4096 subconjuntos que revisaría la fuerza bruta: la cota fraccionaria descarta ramas completas en cuanto queda claro que no pueden superar la mejor solución ya encontrada (Figura 5). Salida de los programas: «Soluciones para 8-Reinas: 92» y «Valor optimo (Branch and Bound): 115».

# III. EJERCICIOS/PROBLEMAS PROPUESTOS

> Nota: en cada ejercicio, además del código y su ejecución, incluyan una breve explicación de qué hace el código y cómo está implementada la solución (qué estructuras de datos usaron, cómo adaptaron el algoritmo al problema, qué decisiones tomaron). No se aceptará únicamente el código copiado sin explicación: la calificación considera qué tan bien pueden justificar y explicar su implementación, no solo si el programa compila y corre correctamente.

## Ejercicio 1

Implementa backtracking para N-Reinas con n = 6 y n = 10. Cuenta las soluciones y los nodos explorados en cada caso. ¿Cómo crece el número de nodos explorados al aumentar n?

## Ejercicio 2

Modifica el backtracking de N-Reinas para que se detenga e imprima solo la PRIMERA solución encontrada, en lugar de contarlas todas. ¿Cuántos nodos se exploran en ese caso comparado con contar las 92 soluciones completas?

## Ejercicio 3

Implementa Branch and Bound para una mochila 0/1 con 20 artículos generados aleatoriamente. Compara el número de nodos explorados contra 2²⁰ (fuerza bruta).

## Ejercicio 4

Implementa backtracking SIN función de cota (es decir, probando todos los subconjuntos posibles de la mochila 0/1) y compara su tiempo de ejecución contra el Branch and Bound del ejercicio resuelto, usando la misma instancia de 12 artículos.

## Ejercicio 5

Aplica backtracking al problema de suma de subconjuntos (subset sum): dado un conjunto de números y un valor objetivo, determinar si existe un subconjunto cuya suma sea exactamente ese valor. Identifica qué condición usarías para podar ramas.

# IV. CUESTIONARIO

1. Si backtracking y la fuerza bruta exploran, en principio, el mismo espacio de soluciones, ¿qué es exactamente lo que hace más rápido a backtracking?
2. ¿Qué función cumple la poda dentro de un algoritmo de backtracking?
3. ¿Qué es la función de cota (bound) en Branch and Bound, y por qué debe ser una sobreestimación (nunca una subestimación) del mejor valor alcanzable?
4. ¿Por qué Branch and Bound explora tan pocos nodos comparado con fuerza bruta en el problema de la mochila 0/1?
5. Comparando backtracking y Branch and Bound (métodos exactos con poda) frente a las heurísticas y metaheurísticas de los Laboratorios 9 y 10 (que no garantizan el óptimo), ¿en qué situaciones preferirías cada enfoque?

# V. REFERENCIAS Y BIBLIOGRAFÍA RECOMENDADAS

- Cormen, T. et al. Introduction to Algorithms (MIT Press, 2022).
- Sedgewick, R. & Wayne, K. Algorithms (Addison-Wesley, 2011).
- Brassard, G. & Bratley, P. Fundamentals of Algorithmics (Prentice Hall, 1996).

# TÉCNICAS E INSTRUMENTOS DE EVALUACIÓN

**Técnicas:**

- Resolución de ejercicios prácticos.
- Redacción escrita.

**Instrumentos:**

- Rúbrica.

# CRITERIOS DE EVALUACIÓN

| Criterio de evaluación / Niveles de expectativa | 1 = Insatisfactorio | 2 = En proceso | 3 = Satisfactorio | 4 = Sobresaliente |
|---|---|---|---|---|
| Informe | El informe es difícil de leer y no cuenta con la información pedida (0 puntos) | El informe incluye la mayor parte de la información solicitada, pero cuesta comprenderlo (2 puntos) | El informe incluye la información solicitada y es comprensible (4 puntos) | El informe está claramente detallado e incluye toda la información solicitada (8 puntos) |
| Cantidad de información | Uno o más temas no han sido tratados (0 puntos) | Todos los temas han sido tratados, pero solo la mayor parte de las preguntas han sido contestadas, como mínimo con una frase cada una (2 puntos) | Todos los temas han sido tratados y todas las preguntas han sido contestadas, aunque de forma breve, con una o dos frases cada una (3 puntos) | Todos los temas han sido tratados y todas las preguntas han sido contestadas con tres o más frases cada una (6 puntos) |
| Calidad de información | La información tiene poco que ver con el tema principal (0 puntos) | La información está relacionada con el tema principal (2 puntos) | La información está claramente relacionada con el tema principal (3 puntos) | La información está claramente relacionada con el tema principal y presenta otros ejemplos (6 puntos) |

