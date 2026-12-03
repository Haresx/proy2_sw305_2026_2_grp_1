// visualizador.hpp : impresión paso a paso de las tablas de PD en consola
#ifndef VISUALIZADOR_HPP
#define VISUALIZADOR_HPP
#include <iostream>
#include <iomanip>
#include <set>
#include <string>
#include <vector>
#include "lcs.hpp"
#include "knapsack.hpp"

inline std::string celda(int v, bool marcada) {
    return marcada ? "[" + std::to_string(v) + "]" : " " + std::to_string(v) + " ";
}
// Tabla L[i][j] de LCS. Las celdas entre [ ] son las coincidencias de la reconstrucción.
inline void imprimir_tabla_lcs(const std::string& X, const std::string& Y) {
    if (X.size() > 25 || Y.size() > 25) { std::cout << "(tabla omitida: cadenas > 25 caracteres)\n"; return; }
    auto L = lcs_tabla(X, Y);
    std::set<std::pair<int,int>> ruta;
    int i = X.size(), j = Y.size();
    while (i > 0 && j > 0) {
        if (X[i-1] == Y[j-1]) { ruta.insert({i, j}); i--; j--; }
        else if (L[i-1][j] >= L[i][j-1]) i--; else j--;
    }
    std::cout << "\nTabla L[i][j]  ([v] = coincidencia usada en la reconstrucción)\n";
    std::cout << std::setw(6) << "" << std::setw(5) << "e";
    for (char c : Y) std::cout << std::setw(5) << c;
    std::cout << "\n";
    for (size_t a = 0; a <= X.size(); a++) {
        std::cout << std::setw(6) << (a == 0 ? std::string("e") : std::string(1, X[a-1]));
        for (size_t b = 0; b <= Y.size(); b++)
            std::cout << std::setw(5) << celda(L[a][b], ruta.count({(int)a, (int)b}) > 0);
        std::cout << "\n";
    }
}
// Tabla K[i][c] de la mochila. Las celdas entre [ ] son donde se toma un ítem.
inline void imprimir_tabla_mochila(const std::vector<int>& w, const std::vector<int>& v, int W) {
    if (w.size() > 20 || W > 30) { std::cout << "(tabla omitida: n > 20 o W > 30)\n"; return; }
    auto K = mochila_tabla(w, v, W);
    std::set<std::pair<int,int>> tomados;
    int c = W;
    for (int i = w.size(); i >= 1; i--)
        if (K[i][c] != K[i-1][c]) { tomados.insert({i, c}); c -= w[i-1]; }
    std::cout << "\nTabla K[i][c]  ([v] = ítem tomado en la reconstrucción)\n";
    std::cout << std::setw(14) << "capacidad c ->";
    for (int cc = 0; cc <= W; cc++) std::cout << std::setw(5) << cc;
    std::cout << "\n";
    for (size_t i = 0; i <= w.size(); i++) {
        std::string et = i == 0 ? "sin items" : "i=" + std::to_string(i) + " w=" + std::to_string(w[i-1]) + " v=" + std::to_string(v[i-1]);
        std::cout << std::setw(14) << et;
        for (int cc = 0; cc <= W; cc++)
            std::cout << std::setw(5) << celda(K[i][cc], tomados.count({(int)i, cc}) > 0);
        std::cout << "\n";
    }
}
#endif
