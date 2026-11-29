#pragma once
#include <random>
#include <string>
#include <vector>

constexpr int N = 3; // tamaño del patrón

// WFC superpuesto, con la misma estructura de tu WFCSolverProb
class WFC {
public:
    WFC(const std::vector<std::string>& muestra, unsigned int semilla);

    bool resolver(int ladoMapa, int maxIntentos);
    char celdaFinal(int x, int y) const;
    int numPatrones() const { return static_cast<int>(patrones.size()); }
    int numReinicios() const { return reinicios; }

private:
    std::vector<std::string> patrones; // N*N caracteres, fila por fila
    std::vector<int> pesos;            // frecuencia de cada patrón
    std::vector<std::vector<std::vector<bool>>> reglas;   // [a][d][b]
    std::vector<std::vector<int>> grid;                   // -1 = sin colapsar
    std::vector<std::vector<std::vector<bool>>> dominios; // [y][x][t]
    int ancho = 0, alto = 0, reinicios = 0;
    std::mt19937 rng;

    void extraerPatrones(const std::vector<std::string>& muestra);
    bool encajan(const std::string& a, const std::string& b, int d) const;
    void construirReglas();
    void reiniciarOla();
    double entropia(int x, int y) const;
    bool buscarCelda(int& mejorX, int& mejorY);
    int colapsar(int x, int y);
    bool propagar(int inicioX, int inicioY);
};