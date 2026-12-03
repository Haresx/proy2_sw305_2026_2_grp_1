// benchmark.hpp : mide tiempos (mediana de varias repeticiones) y escribe un CSV
// Formato: exp,algoritmo,n,m_o_W,tiempo_ms,resultado,memoria_bytes
//  E1 LCS recursivo vs memo vs tab (n pequeño)   E2 LCS escalamiento (+2 filas)
//  E3 LCS segun alfabeto                         E4 Mochila recursivo vs memo vs tab
//  E5 Mochila escalamiento (+1D)                 E6 Mochila variando W (n fijo)
#ifndef BENCHMARK_HPP
#define BENCHMARK_HPP
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <iostream>
#include <vector>
#include "lcs.hpp"
#include "knapsack.hpp"
#include "generador_datos.hpp"

template <class F> double medir(F f, int reps, volatile int* sink) {
    std::vector<double> t;
    for (int r = 0; r < reps; r++) {
        auto a = std::chrono::steady_clock::now(); *sink = f(); auto b = std::chrono::steady_clock::now();
        t.push_back(std::chrono::duration<double, std::milli>(b - a).count());
    }
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];   // mediana
}
// rapido=true usa tamaños menores (unos segundos); false = experimento completo del informe
inline bool ejecutar_benchmark(FILE* out, bool rapido) {
    std::mt19937 rng(2026); volatile int sink = 0; bool ok = true;
    auto progreso = [&](const char* s) { std::cerr << "  " << s << "...\n"; };
    fprintf(out, "exp,algoritmo,n,m_o_W,tiempo_ms,resultado,memoria_bytes\n");
    auto fila = [&](const char* e, const char* a, int n, int m, double t, int r, size_t mem) {
        fprintf(out, "%s,%s,%d,%d,%.6f,%d,%zu\n", e, a, n, m, t, r, mem); };

    progreso("E1 LCS recursivo vs memoization vs tabulation");
    for (int n = 6; n <= (rapido ? 14 : 16); n += 2) {
        std::string X = gen_cadena(n, 4, rng), Y = gen_cadena(n, 4, rng); int r1=0, r2=0, r3=0;
        double t1 = medir([&]{ return r1 = lcs_recursivo(X, Y, n, n); }, 3, &sink);
        double t2 = medir([&]{ return r2 = lcs_memoization(X, Y); }, 3, &sink);
        double t3 = medir([&]{ return r3 = lcs_tabulacion(X, Y); }, 3, &sink);
        ok &= (r1 == r2 && r2 == r3);
        fila("E1","LCS_recursivo",n,n,t1,r1,0);
        fila("E1","LCS_memo",n,n,t2,r2,(size_t)(n+1)*(n+1)*4);
        fila("E1","LCS_tab",n,n,t3,r3,(size_t)(n+1)*(n+1)*4);
    }
    progreso("E2 LCS escalamiento");
    std::vector<int> tam = rapido ? std::vector<int>{250,500,1000,2000} : std::vector<int>{250,500,1000,2000,4000,8000};
    for (int n : tam) {
        std::string X = gen_cadena(n, 4, rng), Y = gen_cadena(n, 4, rng);
        int reps = n >= 4000 ? 5 : 10, rm=-2, rt=-2, rd=-2; size_t cel = (size_t)(n+1)*(n+1);
        if (n <= 4000) {
            double tm = medir([&]{ return rm = lcs_memoization(X, Y); }, reps, &sink);
            double tt = medir([&]{ return rt = lcs_tabulacion(X, Y); }, reps, &sink);
            fila("E2","LCS_memo",n,n,tm,rm,cel*4); fila("E2","LCS_tab",n,n,tt,rt,cel*4);
        }
        double td = medir([&]{ return rd = lcs_dos_filas(X, Y); }, reps, &sink);
        if (n <= 4000) ok &= (rm == rt && rt == rd);
        fila("E2","LCS_2filas",n,n,td,rd,(size_t)2*(n+1)*4);
    }
    progreso("E3 LCS segun alfabeto");
    for (int sg : {2, 4, 20, 26}) {
        int n = rapido ? 1000 : 2000; int r = 0;
        std::string X = gen_cadena(n, sg, rng), Y = gen_cadena(n, sg, rng);
        double t = medir([&]{ return r = lcs_tabulacion(X, Y); }, 10, &sink);
        char nom[40]; snprintf(nom, sizeof nom, "LCS_tab_sigma%d", sg);
        fila("E3", nom, n, n, t, r, (size_t)(n+1)*(n+1)*4);
    }
    progreso("E4 Mochila recursivo vs memoization vs tabulation");
    for (int n = 10; n <= (rapido ? 22 : 26); n += 2) {
        std::vector<int> w, v; gen_items(n, rng, w, v); int W = 10*n, r1=0, r2=0, r3=0;
        double t1 = medir([&]{ return r1 = mochila_recursivo(w, v, n, W); }, 3, &sink);
        double t2 = medir([&]{ return r2 = mochila_memoization(w, v, W); }, 3, &sink);
        double t3 = medir([&]{ return r3 = mochila_tabulacion(w, v, W); }, 3, &sink);
        ok &= (r1 == r2 && r2 == r3);
        fila("E4","Mochila_recursivo",n,W,t1,r1,0);
        fila("E4","Mochila_memo",n,W,t2,r2,(size_t)(n+1)*(W+1)*4);
        fila("E4","Mochila_tab",n,W,t3,r3,(size_t)(n+1)*(W+1)*4);
    }
    progreso("E5 Mochila escalamiento");
    std::vector<int> its = rapido ? std::vector<int>{100,200,400,800} : std::vector<int>{100,200,400,800,1600,3200};
    for (int n : its) {
        std::vector<int> w, v; gen_items(n, rng, w, v); int W = 10*n, reps = n >= 1600 ? 5 : 10, rm=-2, rt=-2, r1=-2;
        size_t cel = (size_t)(n+1)*(W+1);
        if (n <= 1600) {
            double tm = medir([&]{ return rm = mochila_memoization(w, v, W); }, reps, &sink);
            double tt = medir([&]{ return rt = mochila_tabulacion(w, v, W); }, reps, &sink);
            fila("E5","Mochila_memo",n,W,tm,rm,cel*4); fila("E5","Mochila_tab",n,W,tt,rt,cel*4);
        }
        double td = medir([&]{ return r1 = mochila_1d(w, v, W); }, reps, &sink);
        if (n <= 1600) ok &= (rm == rt && rt == r1);
        fila("E5","Mochila_1D",n,W,td,r1,(size_t)(W+1)*4);
    }
    progreso("E6 Mochila variando W (n = 500)");
    for (int W : (rapido ? std::vector<int>{1000,2000,4000,8000} : std::vector<int>{1000,2000,4000,8000,16000,32000})) {
        std::vector<int> w, v; gen_items(500, rng, w, v); int r = 0;
        double t = medir([&]{ return r = mochila_1d(w, v, W); }, 10, &sink);
        fila("E6","Mochila_1D",500,W,t,r,(size_t)(W+1)*4);
    }
    return ok;
}
#endif
