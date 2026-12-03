# Laboratorio de Programación Dinámica: LCS y Mochila 0/1
Curso: Algoritmia y Estructura de Datos Avanzada (SW305-V) · Tema 1b · UNI-FIIS

## Estructura
```
src/
  lcs.hpp              LCS: recursivo, memoization, tabulation, reconstrucción, dos filas
  knapsack.hpp         Mochila 0/1: recursivo, memoization, tabulation 2D, reconstrucción, 1D
  generador_datos.hpp  Datos aleatorios y lectura de CSV (ítems) / FASTA o texto (cadenas)
  visualizador.hpp     Tablas de PD en consola con la ruta de reconstrucción marcada
  verificacion.hpp     Pruebas aleatorias contra fuerza bruta (6 000 casos)
  benchmark.hpp        Mediciones (mediana) -> CSV: modo rápido y completo
  main.cpp             Menú interactivo y modo por comandos
  pruebas.cpp          Pruebas para compilar con sanitizers
datos/                 items_ejemplo.csv, adn_ejemplo.txt
graficos.py            Genera las 6 figuras del informe desde el CSV
Makefile
```

## Compilar y usar
```
make                 # compila ./pd
./pd                 # menú interactivo (LCS, Mochila, Benchmark, Verificación)
./pd test            # verificación aleatoria
make pruebas         # pruebas con AddressSanitizer + UBSan
make bench-rapido    # benchmark de unos segundos -> resultados.csv
make bench           # benchmark completo del informe (varios minutos)
pip install matplotlib numpy
make graficos        # figuras en graficos/
```
Sin make: `g++ -O2 -std=c++17 -o pd src/main.cpp`  y  `python3 graficos.py resultados.csv graficos`.

## Formato del CSV de resultados
`exp,algoritmo,n,m_o_W,tiempo_ms,resultado,memoria_bytes`
E1 LCS recursivo/memo/tab · E2 LCS escalamiento · E3 LCS según alfabeto ·
E4 Mochila recursivo/memo/tab · E5 Mochila escalamiento · E6 Mochila variando W.

## Notas
- Recursión pura: el menú la omite si n+m > 32 (LCS) o n > 26 (mochila) por su costo exponencial.
- Memoization y tabulation 2D usan memoria Θ(nm) o Θ(nW): evite tamaños muy grandes (el modo completo llega a ~100 MiB).
- Para el informe, ejecute `make bench` en su equipo y actualice la sección 5.1 con su hardware.
