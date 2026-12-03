// main.cpp : Laboratorio de Programación Dinámica (LCS y Mochila 0/1)
// Uso interactivo:  ./pd
// Uso por comandos: ./pd bench resultados.csv [rapido]   |   ./pd test
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include "lcs.hpp"
#include "knapsack.hpp"
#include "generador_datos.hpp"
#include "visualizador.hpp"
#include "verificacion.hpp"
#include "benchmark.hpp"
using namespace std;

static mt19937 rng(2026);

static string leer_linea(const string& msg) {
    cout << msg; string s; getline(cin, s); return s;
}
static int leer_int(const string& msg, int def) {
    string s = leer_linea(msg);
    try { return s.empty() ? def : stoi(s); } catch (...) { return def; }
}
template <class F> static double cronometrar(F f) {
    auto a = chrono::steady_clock::now(); f(); auto b = chrono::steady_clock::now();
    return chrono::duration<double, milli>(b - a).count();
}

// ---------------- Módulo LCS ----------------
static void menu_lcs() {
    cout << "\n=== LCS: Subsecuencia Común Más Larga ===\n"
            "Entrada: 1) escribir dos cadenas  2) leer archivo (FASTA o 2 líneas)\n"
            "         3) ejemplo clásico (AGGTAB / GXTXAYB)  4) ejemplo ADN  5) aleatorias\n";
    int op = leer_int("Opción [3]: ", 3); string X, Y;
    if (op == 1) { X = leer_linea("Cadena X: "); Y = leer_linea("Cadena Y: "); }
    else if (op == 2) {
        string ruta = leer_linea("Ruta del archivo [datos/adn_ejemplo.txt]: "); if (ruta.empty()) ruta = "datos/adn_ejemplo.txt";
        if (!leer_dos_cadenas(ruta, X, Y)) { cout << "No se pudo leer el archivo.\n"; return; }
    }
    else if (op == 4) { X = "ACCGGTCGAGTGCGCGGAAGCCGGCCGAA"; Y = "GTCGTTCGGAATGCCGTTGCTCTGTAAA"; }
    else if (op == 5) { int n = leer_int("Longitud n = m [1000]: ", 1000), sg = leer_int("Tamaño del alfabeto [4]: ", 4);
                        X = gen_cadena(n, sg, rng); Y = gen_cadena(n, sg, rng); }
    else { X = "AGGTAB"; Y = "GXTXAYB"; }
    cout << "|X| = " << X.size() << ", |Y| = " << Y.size() << "\n"
            "Variante: 1) recursión pura  2) memoization  3) tabulation  4) dos filas (memoria O(min))  5) comparar todas\n";
    int v = leer_int("Opción [5]: ", 5);
    int n = X.size(), m = Y.size(); bool rec_ok = (n + m <= 32);
    auto ejecutar = [&](int var) {
        int r = 0; double t = 0; const char* nom = "";
        switch (var) {
            case 1: nom = "Recursión pura"; if (!rec_ok) { cout << "  Recursión pura: omitida (n+m > 32, costo exponencial)\n"; return; }
                    t = cronometrar([&]{ r = lcs_recursivo(X, Y, n, m); }); break;
            case 2: nom = "Memoization";    t = cronometrar([&]{ r = lcs_memoization(X, Y); }); break;
            case 3: nom = "Tabulation";     t = cronometrar([&]{ r = lcs_tabulacion(X, Y); }); break;
            default: nom = "Dos filas";     t = cronometrar([&]{ r = lcs_dos_filas(X, Y); }); break;
        }
        printf("  %-15s longitud LCS = %d   tiempo = %.4f ms\n", nom, r, t);
    };
    cout << "\nResultados:\n";
    if (v == 5) for (int k = 1; k <= 4; k++) ejecutar(k); else ejecutar(v);
    if (n <= 200 && m <= 200) cout << "\nSubsecuencia (reconstrucción): " << lcs_reconstruir(X, Y) << "\n";
    else cout << "\n(Reconstrucción omitida: cadenas muy largas para mostrar)\n";
    imprimir_tabla_lcs(X, Y);
    cout << "Memoria de la tabla completa: " << (size_t)(n+1)*(m+1)*4 << " bytes;  con dos filas: "
         << (size_t)2*(min(n, m)+1)*4 << " bytes\n";
}

// ---------------- Módulo Mochila ----------------
static void menu_mochila() {
    cout << "\n=== Mochila 0/1: selección óptima con presupuesto ===\n"
            "Entrada: 1) leer CSV (nombre,peso,valor)  2) ejemplo pequeño  3) aleatorio\n";
    int op = leer_int("Opción [2]: ", 2);
    vector<Item> items; vector<int> w, v; int W = 0;
    if (op == 1) {
        string ruta = leer_linea("Ruta del CSV [datos/items_ejemplo.csv]: "); if (ruta.empty()) ruta = "datos/items_ejemplo.csv";
        if (!leer_items_csv(ruta, items)) { cout << "No se pudo leer el CSV.\n"; return; }
        W = leer_int("Capacidad / presupuesto W [50]: ", 50);
    } else if (op == 3) {
        int n = leer_int("Número de ítems n [500]: ", 500); W = leer_int("Capacidad W [5000]: ", 5000);
        gen_items(n, rng, w, v); for (int i = 0; i < n; i++) items.push_back({"item" + to_string(i+1), w[i], v[i]});
    } else {
        items = {{"A",1,1},{"B",3,4},{"C",4,5},{"D",5,7}}; W = 7;
    }
    w.clear(); v.clear(); for (auto& it : items) { w.push_back(it.peso); v.push_back(it.valor); }
    int n = items.size();
    cout << "n = " << n << " ítems, W = " << W << "\n"
            "Variante: 1) recursión pura  2) memoization  3) tabulation 2D  4) arreglo 1D  5) comparar todas\n";
    int var = leer_int("Opción [5]: ", 5); bool rec_ok = (n <= 26);
    auto ejecutar = [&](int k) {
        int r = 0; double t = 0; const char* nom = "";
        switch (k) {
            case 1: nom = "Recursión pura"; if (!rec_ok) { cout << "  Recursión pura: omitida (n > 26, costo 2^n)\n"; return; }
                    t = cronometrar([&]{ r = mochila_recursivo(w, v, n, W); }); break;
            case 2: nom = "Memoization";    t = cronometrar([&]{ r = mochila_memoization(w, v, W); }); break;
            case 3: nom = "Tabulation 2D";  t = cronometrar([&]{ r = mochila_tabulacion(w, v, W); }); break;
            default: nom = "Arreglo 1D";    t = cronometrar([&]{ r = mochila_1d(w, v, W); }); break;
        }
        printf("  %-15s valor óptimo = %d   tiempo = %.4f ms\n", nom, r, t);
    };
    cout << "\nResultados:\n";
    if (var == 5) for (int k = 1; k <= 4; k++) ejecutar(k); else ejecutar(var);
    if ((size_t)(n + 1) * (W + 1) <= 400000000ULL / 4) {
        int pw = 0, pv = 0; cout << "\nÍtems elegidos (reconstrucción):\n";
        for (int i : mochila_reconstruir(w, v, W)) { printf("  - %-12s peso %d  valor %d\n", items[i].nombre.c_str(), w[i], v[i]); pw += w[i]; pv += v[i]; }
        printf("  Total: peso %d / %d, valor %d\n", pw, W, pv);
    } else cout << "\n(Reconstrucción omitida: la tabla 2D sería demasiado grande; use la variante 1D)\n";
    imprimir_tabla_mochila(w, v, W);
    cout << "Memoria de la tabla completa: " << (size_t)(n+1)*(W+1)*4 << " bytes;  con arreglo 1D: " << (size_t)(W+1)*4 << " bytes\n";
}

// ---------------- Benchmark y verificación ----------------
static void menu_benchmark() {
    string modo = leer_linea("Modo: 1) rápido (segundos)  2) completo (como en el informe, minutos) [1]: ");
    bool rapido = modo != "2";
    string ruta = leer_linea("Archivo de salida [resultados.csv]: "); if (ruta.empty()) ruta = "resultados.csv";
    FILE* f = fopen(ruta.c_str(), "w"); if (!f) { cout << "No se pudo crear " << ruta << "\n"; return; }
    cout << "Ejecutando benchmark (" << (rapido ? "rápido" : "completo") << ")...\n";
    bool ok = ejecutar_benchmark(f, rapido); fclose(f);
    cout << (ok ? "Todas las variantes coinciden. " : "ATENCIÓN: hubo discrepancias. ")
         << "Resultados en " << ruta << "\nGrafique con:  python3 graficos.py " << ruta << "\n";
}

int main(int argc, char** argv) {
    if (argc >= 2 && !strcmp(argv[1], "test")) return verificacion_aleatoria() ? 0 : 1;
    if (argc >= 3 && !strcmp(argv[1], "bench")) {
        FILE* f = fopen(argv[2], "w"); if (!f) { perror("fopen"); return 1; }
        bool ok = ejecutar_benchmark(f, argc >= 4 && !strcmp(argv[3], "rapido")); fclose(f); return ok ? 0 : 1;
    }
    for (;;) {
        cout << "\n========== LABORATORIO DE PROGRAMACIÓN DINÁMICA ==========\n"
                " 1) LCS - Subsecuencia común más larga\n"
                " 2) Mochila 0/1\n"
                " 3) Benchmark (genera CSV para los gráficos)\n"
                " 4) Verificación aleatoria de las variantes\n"
                " 0) Salir\n";
        int op = leer_int("Opción: ", 0);
        if (op == 1) menu_lcs(); else if (op == 2) menu_mochila();
        else if (op == 3) menu_benchmark(); else if (op == 4) verificacion_aleatoria();
        else break;
        if (!cin) break;
    }
    cout << "Hasta luego.\n"; return 0;
}
