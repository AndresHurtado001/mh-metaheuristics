# MH — Metaheurísticas para optimización

Implementaciones en C++ de metaheurísticas clásicas aplicadas a dos problemas:
la **selección de nodos influyentes** (SNIMP) sobre grafos reales y la
**optimización continua** con funciones de benchmark CEC17.

## Prácticas

| Directorio | Contenido |
|---|---|
| [`p1`](p1/) | Modelado del problema SNIMP + búsqueda voraz, búsqueda local y búsqueda aleatoria |
| [`p2`](p2/) | Algoritmos genéticos (AGE/AGG con y sin orden) y meméticos (`AM-(10, 1.0)`, `AM-(10, 0.1)`, `AM-(10, 0.1mej)`) |
| [`p3`](p3/) | GRASP (con y sin búsqueda local), ILS, ILS-ES, enfriamiento simulado y BMB |
| [`trabajo-final`](trabajo-final/) | SCA y SCA memético (MSCA) sobre CEC17 |

## Problema SNIMP

Dado un grafo, se selecciona un conjunto de nodos semilla para maximizar la
propagación de influencia. Los grafos de prueba están en `p*/data/`:

- `ca-GrQc.txt`
- `p2p-Gnutella05.txt`
- `p2p-Gnutella08.txt`
- `p2p-Gnutella25.txt`

El problema y las estructuras comunes viven en `common/` y `inc/snimpproblem.h`.

## Compilar

Cada práctica es un proyecto CMake independiente. Requiere `cmake` y un
compilador C++17:

```bash
cd p3
mkdir -p build && cd build
cmake ..
make -j
```

## Ejecutar

El binario recibe hasta cinco semillas aleatorias:

```bash
./main 1 2 3 4 5
```

Cada práctica imprime los resultados de los algoritmos sobre cada grafo. Los
experimentos del trabajo final se guardan en `results_SCA/` y `results_MSCA/`.

## Trabajo final

`trabajo-final/code/` contiene:

- `sinecosine.cpp`: algoritmo SCA.
- `memetic_sinecosine.cpp`: variante memética MSCA.
- `cec17*.c`: funciones de benchmark CEC17.
- `wrappers/`: utilidades en Python y Julia.
- `results_*/`: resultados por dimensión (10, 30, 50).

Los datos de entrada de CEC17 (`input_data/`, ~41 MB) no se versionan para no
hinchar el repositorio; se pueden regenerar con los scripts del benchmark.

## Documentación

- `trabajo-final/Memoria Práctica Alternativa MH.pdf`
- `trabajo-final/Algoritmo del Seno-Coseno (SCA).pptx`

## Créditos

Prácticas de **Metaheurísticas**, Universidad de Granada. El esqueleto común
(`common/`, interfaces y utilidades) forma parte del material docente.
Implementación de los algoritmos, experimentación y memoria: **Andrés Hurtado
Morón**.

## Licencia

MIT para las implementaciones. El material docente base conserva su licencia
original. Consulta [LICENSE](LICENSE).
