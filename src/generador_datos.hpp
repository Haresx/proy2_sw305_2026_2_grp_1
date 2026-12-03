// generador_datos.hpp : generación y lectura de datos de prueba
#ifndef GENERADOR_DATOS_HPP
#define GENERADOR_DATOS_HPP
#include <string>
#include <vector>
#include <random>
#include <fstream>
#include <sstream>
using std::string; using std::vector;

struct Item { string nombre; int peso; int valor; };

// Cadena aleatoria de longitud n sobre un alfabeto de sigma símbolos (sigma=4 -> ADN: A,B,C,D)
inline string gen_cadena(int n, int sigma, std::mt19937& rng) {
    string s(n, 'A');
    for (auto& ch : s) ch = 'A' + rng() % sigma;
    return s;
}
// Ítems con pesos en [1,50] y valores en [1,100]
inline void gen_items(int n, std::mt19937& rng, vector<int>& w, vector<int>& v) {
    w.resize(n); v.resize(n);
    for (int i = 0; i < n; i++) { w[i] = 1 + rng() % 50; v[i] = 1 + rng() % 100; }
}
// Lee ítems de un CSV "nombre,peso,valor" (la primera línea puede ser cabecera)
inline bool leer_items_csv(const string& ruta, vector<Item>& items) {
    std::ifstream in(ruta); if (!in) return false;
    string linea; items.clear();
    while (std::getline(in, linea)) {
        if (linea.empty() || linea[0] == '#') continue;
        std::stringstream ss(linea); string nom, p, v;
        if (!std::getline(ss, nom, ',') || !std::getline(ss, p, ',') || !std::getline(ss, v, ',')) continue;
        try { items.push_back({nom, std::stoi(p), std::stoi(v)}); } catch (...) { /* cabecera */ }
    }
    return !items.empty();
}
// Lee dos secuencias: FASTA (dos registros '>') o texto plano (dos primeras líneas no vacías)
inline bool leer_dos_cadenas(const string& ruta, string& a, string& b) {
    std::ifstream in(ruta); if (!in) return false;
    vector<string> regs; string linea; bool fasta = false;
    while (std::getline(in, linea)) {
        while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' ')) linea.pop_back();
        if (linea.empty()) continue;
        if (linea[0] == '>') { fasta = true; regs.push_back(""); }
        else if (fasta) regs.back() += linea;
        else regs.push_back(linea);
    }
    if (regs.size() < 2) return false;
    a = regs[0]; b = regs[1]; return true;
}
#endif
