// pruebas.cpp : compilar con sanitizers para verificar corrección y ausencia de errores de memoria
#include "verificacion.hpp"
int main() { return verificacion_aleatoria() ? 0 : 1; }
