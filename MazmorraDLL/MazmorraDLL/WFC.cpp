#include "pch.h" // siempre primero
#include "WFC.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>

// windows.h (en pch.h) define max y min como macros y rompe ::max()
#undef max
#undef min

// Direcciones: 0 arriba, 1 derecha, 2 abajo, 3 izquierda
static const int DX[4] = { 0, 1, 0, -1 };
static const int DY[4] = { -1, 0, 1, 0 };

WFC::WFC(const std::vector<std::string>& muestra, unsigned int semilla) : rng(semilla) {
    extraerPatrones(muestra);
    construirReglas();
}

// TODO 1: recorrer la muestra con una ventana de N x N
// Pista a) ¿Hasta qué x e y puede llegar la ventana sin salirse?
// Pista b) muestra[y].substr(x, N) te da una fila del patrón; une N filas.
// Pista c) Busca el patrón con std::find en 'patrones'. Si es nuevo, agrégalo
//          con peso 1; si ya existe, suma 1 a su peso.
void WFC::extraerPatrones(const std::vector<std::string>& muestra) {}

// TODO 2: ¿coinciden a y b si b está desplazado una casilla en dirección d?
// Pista a) La casilla (x, y) de a corresponde a (x - DX[d], y - DY[d]) de b.
// Pista b) Compara solo si esa casilla cae dentro de b (zona solapada).
// Pista c) Basta una diferencia para retornar false.
// Pista d) La casilla (x, y) de un patrón está en el índice y * N + x.
bool WFC::encajan(const std::string& a, const std::string& b, int d) const {
    return false;
}

// Precalcula qué patrones pueden ser vecinos (el "propagador")
void WFC::construirReglas() {
    int n = numPatrones();
    reglas.assign(n, std::vector<std::vector<bool>>(4, std::vector<bool>(n, false)));
    for (int a = 0; a < n; ++a)
        for (int d = 0; d < 4; ++d)
            for (int b = 0; b < n; ++b)
                reglas[a][d][b] = encajan(patrones[a], patrones[b], d);
}

// Deja la ola con todos los patrones posibles
void WFC::reiniciarOla() {
    grid.assign(alto, std::vector<int>(ancho, -1));
    dominios.assign(alto, std::vector<std::vector<bool>>(ancho, std::vector<bool>(numPatrones(), true)));
}

// Entropía de Shannon, igual que en tu lab (la frecuencia es el peso)
double WFC::entropia(int x, int y) const {
    double suma = 0.0, sumaLog = 0.0;
    int posibles = 0;
    for (int t = 0; t < numPatrones(); ++t) {
        if (!dominios[y][x][t]) continue;
        double w = pesos[t];
        suma += w;
        sumaLog += w * std::log(w);
        ++posibles;
    }
    if (posibles <= 1) return 0.0;
    return std::log(suma) - sumaLog / suma;
}

// TODO 3 (Observe): celda sin colapsar con menor entropía
// Pista: es tu findLowestEntropyCell. Guarda la celda en mejorX y mejorY,
// y retorna false si ya no queda ninguna.
bool WFC::buscarCelda(int& mejorX, int& mejorY) {
    return false;
}

// TODO 4 (Collapse): elegir un patrón posible según su peso
// Pista: es tu collapseCell, usando pesos[t] como peso de cada candidato.
int WFC::colapsar(int x, int y) {
    return -1;
}

// Propagate (flood fill), igual que en tu lab
bool WFC::propagar(int inicioX, int inicioY) {
    std::queue<std::pair<int, int>> cola;
    cola.push({ inicioX, inicioY });

    while (!cola.empty()) {
        auto [cx, cy] = cola.front();
        cola.pop();

        for (int d = 0; d < 4; ++d) {
            int nx = cx + DX[d];
            int ny = cy + DY[d];
            if (nx < 0 || nx >= ancho || ny < 0 || ny >= alto) continue;

            bool cambio = false;
            int quedan = 0;

            for (int b = 0; b < numPatrones(); ++b) {
                if (!dominios[ny][nx][b]) continue;

                // ¿Algún patrón de la celda actual permite a b?
                bool apoyado = false;
                for (int a = 0; a < numPatrones(); ++a) {
                    if (dominios[cy][cx][a] && reglas[a][d][b]) { apoyado = true; break; }
                }

                if (!apoyado) { dominios[ny][nx][b] = false; cambio = true; }
                else ++quedan;
            }

            if (quedan == 0) return false; // contradicción
            if (cambio) cola.push({ nx, ny });
        }
    }
    return true;
}

// Observar, colapsar y propagar; reinicia si hay contradicción
bool WFC::resolver(int ladoMapa, int maxIntentos) {
    ancho = alto = ladoMapa - N + 1;

    for (reinicios = 0; reinicios < maxIntentos; ++reinicios) {
        reiniciarOla();
        bool contradiccion = false;
        int x = 0, y = 0;

        while (buscarCelda(x, y)) {
            if (colapsar(x, y) == -1 || !propagar(x, y)) { contradiccion = true; break; }
        }

        if (!contradiccion) return true;
    }
    return false;
}

// Carácter del mapa final en (x, y)
char WFC::celdaFinal(int x, int y) const {
    // Las últimas filas y columnas salen del último patrón
    int cx = x < ancho ? x : ancho - 1;
    int cy = y < alto ? y : alto - 1;
    int t = grid[cy][cx];
    if (t < 0) return '?';
    return patrones[t][(y - cy) * N + (x - cx)];
}