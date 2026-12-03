// verificacion.hpp : pruebas de corrección contra fuerza bruta (sin assert, funciona con -O2)
#ifndef VERIFICACION_HPP
#define VERIFICACION_HPP
#include <iostream>
#include <random>
#include "lcs.hpp"
#include "knapsack.hpp"

inline bool es_subsecuencia(const std::string& s, const std::string& t) {
    size_t k = 0; for (char c : t) if (k < s.size() && s[k] == c) k++; return k == s.size();
}
// Devuelve true si las 'casos' pruebas aleatorias de cada problema pasan.
inline bool verificacion_aleatoria(int casos = 3000, unsigned semilla = 7) {
    std::mt19937 rng(semilla); int fallos = 0;
    auto chk = [&](bool ok, const char* msg) { if (!ok) { fallos++; if (fallos <= 5) std::cerr << "FALLO: " << msg << "\n"; } };
    for (int it = 0; it < casos; it++) {
        int n = rng() % 13, m = rng() % 13, sg = 1 + rng() % 4;
        std::string X(n, 'a'), Y(m, 'a');
        for (auto& c : X) c = 'a' + rng() % sg;
        for (auto& c : Y) c = 'a' + rng() % sg;
        int r = lcs_recursivo(X, Y, n, m);
        chk(r == lcs_memoization(X, Y), "LCS memoization");
        chk(r == lcs_tabulacion(X, Y), "LCS tabulation");
        chk(r == lcs_dos_filas(X, Y) && r == lcs_dos_filas(Y, X), "LCS dos filas");
        std::string z = lcs_reconstruir(X, Y);
        chk((int)z.size() == r && es_subsecuencia(z, X) && es_subsecuencia(z, Y), "LCS reconstruccion");
    }
    for (int it = 0; it < casos; it++) {
        int n = rng() % 13, W = rng() % 60;
        std::vector<int> w(n), v(n);
        for (int i = 0; i < n; i++) { w[i] = 1 + rng() % 25; v[i] = 1 + rng() % 40; }
        int best = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            int pw = 0, pv = 0;
            for (int i = 0; i < n; i++) if (mask >> i & 1) { pw += w[i]; pv += v[i]; }
            if (pw <= W && pv > best) best = pv;
        }
        chk(best == mochila_recursivo(w, v, n, W), "Mochila recursivo");
        chk(best == mochila_memoization(w, v, W), "Mochila memoization");
        chk(best == mochila_tabulacion(w, v, W), "Mochila tabulation");
        chk(best == mochila_1d(w, v, W), "Mochila 1D");
        int sw = 0, sv = 0; for (int i : mochila_reconstruir(w, v, W)) { sw += w[i]; sv += v[i]; }
        chk(sw <= W && sv == best, "Mochila reconstruccion");
    }
    std::cout << (fallos == 0 ? "OK: " : "FALLOS: ") << (fallos == 0 ? 2 * casos : fallos)
              << (fallos == 0 ? " casos aleatorios superados (LCS + Mochila)\n" : " pruebas fallidas\n");
    return fallos == 0;
}
#endif
