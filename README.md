# Prueba Diagnóstica - Lenguajes y Compiladores

Este repositorio contiene las soluciones a la prueba diagnóstica de la materia de Lenguajes y Compiladores.

[Video de Defensa](https://youtu.be/g3Wz-boJidQ)

## Estructura del Repositorio

El proyecto está organizado en carpetas, cada una correspondiente a uno de los problemas planteados en la prueba:

-   `Problema1/`: Solución al problema de validación de notación FEN.
-   `Problema2/`: Solución al problema de generación de coeficientes de polinomios con el triángulo de Pascal y medición de rendimiento.
-   `Problema3/`: Solución al problema de reconocimiento de patrones (notación científica, IPs, correos).
-   `Problema4/`: Solución al problema de traducción de palabras reservadas de C.

Cada carpeta contiene el código fuente, un `Makefile` para la compilación (si aplica), y un `README.md` específico con instrucciones detalladas sobre cómo compilar y ejecutar la solución.

Las tecnologias usadas son el *lenguaje C* y el [*lenguaje Go*](https://go.dev/), sin usar librerias externas más alla de las librerias estandar de cada lenguaje.

## Descripción de los Problemas

A continuación se presenta un resumen de cada problema. Para una descripción completa, consulte el archivo [Problemas.md](Problemas.md).

### Problema 1: Notación FEN
Dado una cadena `C`, valide si `C` se encuentra en notación FEN (Forsyth-Edwards Notation), utilizada para describir posiciones en una partida de ajedrez.

#### Resumen de la Implementación
La solución en C parsea la cadena FEN dividiéndola en sus seis campos estándar. Realiza una validación rigurosa de cada campo contra las reglas de la notación, verificando la correcta disposición de las piezas, el estado del juego (color activo, enroques) y los contadores de movimientos.

### Problema 2: Polinomio (x+1)^n
Dado un entero no negativo `n`, se pide:
a) Generar los coeficientes del polinomio `(x+1)^n` utilizando el triángulo de Pascal y memoria dinámica.
b) Mostrar el polinomio resultante.
c) Calcular `f(x) = (x+1)^n` para un `x` dado, mostrando los pasos.
d) Implementar la solución en dos lenguajes diferentes y comparar sus tiempos de ejecución para `n=100`, guardando el resultado en un archivo.

#### Resumen de la Implementación
Este problema se resolvió en C y Go. Ambas implementaciones generan los coeficientes binomiales construyendo iterativamente las filas del triángulo de Pascal. La versión de C utiliza gestión manual de memoria dinámica (`malloc`/`free`), mientras que la versión de Go aprovecha los *slices* nativos para un manejo de memoria más simple. Un script de shell automatiza la compilación, ejecución y medición de rendimiento de ambos programas.

### Problema 3: Reconocimiento de Cadenas
Implementar un programa que reconozca y valide las siguientes cadenas:
*   Expresiones en notación científica.
*   Direcciones IP.
*   Correos electrónicos.

#### Resumen de la Implementación
La solución en C utiliza un conjunto de funciones dedicadas para cada patrón. La notación científica se valida usando la función de librería `strtod`. Las direcciones IP se parsean y validan con `sscanf` para verificar su estructura y el rango de sus componentes. La validación de correos electrónicos se realiza con un analizador manual que comprueba la estructura y las reglas de caracteres para las partes local y de dominio.

### Problema 4: Traducción de Palabras Reservadas de C
Para un programa escrito en lenguaje C y cargado dinámicamente en memoria, verificar la existencia de palabras reservadas del lenguaje y traducirlas a su equivalente en español.

#### Resumen de la Implementación
El programa en C carga un archivo de código fuente en memoria. Posteriormente, implementa un analizador léxico simple que recorre el código, identificando y omitiendo comentarios y cadenas de texto. Cuando encuentra una palabra clave potencial, la contrasta con un diccionario predefinido y, si hay coincidencia, imprime su traducción al español.

## Ponderación y Entrega

**Ponderación Total:** 10%

*   **Programa (5%):**
    *   Código fuente.
    *   Scripts de instalación de los componentes dependientes del lenguaje donde implemente la solución.
    *   Crear archivo `README.md`.
    *   Entregar una dirección de repositorio Git que contendrá 4 carpetas: `Problema1`, `Problema2`, `Problema3` y `Problema4`.
    *   Incluir el link de la defensa.

*   **Defensas (5%):**
    *   Explicación del código y demostración.
    *   La entrega debe ser en formato de video de YouTube (no Shorts).
    *   **Observación:** En caso de que el video no se aprecie o visualice el código explicado, o el audio no se escuche, la calificación será la mínima (uno) para la defensa.
    *   El tiempo máximo de cada video será de 20 minutos.