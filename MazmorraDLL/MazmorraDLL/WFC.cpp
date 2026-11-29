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

void WFC::extraerPatrones(const std::vector<std::string>& muestra) {
	int alto = static_cast<int>(muestra.size());
	int ancho = static_cast<int>(muestra[0].size());

    for (int y = 0; y + N <= alto; y++) {
        for (int x = 0; x + N <= ancho; x++) {
            //armar el patron de NxN
            std::string patron;
            for (int j = 0; j < N; j++) {
                patron += muestra[y + j].substr(x, N);
            }

            //ver si ya estaba
            auto it = std::find(patrones.begin(), patrones.end(), patron);
            if (it == patrones.end()) {
                patrones.push_back(patron);
                pesos.push_back(1);
            }
            else {
                int indice = static_cast<int>(it - patrones.begin());
				pesos[indice]++;
            }
        }
    }

}

bool WFC::encajan(const std::string& a, const std::string& b, int d) const {
    //recorrer patron
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            //posicion de casilla vista desde b 
			int bx = x - DX[d];
			int by = y - DY[d];

            //si cae fuera de b, no hay solapamiento
            if (bx < 0 || bx >= N || by < 0 || by >= N) continue;

			//en zona solapada los caracteres deben coincidir
			if (a[y * N + x] != b[by * N + bx]) return false;
        }
    }
    return true; //sin diferencia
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


bool WFC::buscarCelda(int& mejorX, int& mejorY) {
	double menorEntropia = std::numeric_limits<double>::max();
    std::uniform_real_distribution<double> ruido(0.0, 1e-6); // para desempatar
    bool encontrada = false;

    for (int y = 0; y < alto; ++y) {
        for (int x = 0; x < ancho; ++x) {
            //Ignorar las celdas ya colapsadas
            if (grid[y][x] != -1) continue;

            //calcular su entropía
            double e = entropia(x, y) + ruido(rng);

            // guardar la menor
            if (e < menorEntropia) {
                menorEntropia = e;
                mejorX = x;
                mejorY = y;
                encontrada = true;
            }
        }
    }
    return encontrada; //ya no quedan celdas
}

int WFC::colapsar(int x, int y) {
    //juntar los patrones posibles y sus pesos
    std::vector<int> candidatos;
    std::vector<int> pesosCandidatos;
    for (int t = 0; t < numPatrones(); ++t) {
        if (dominios[y][x][t]) {
            candidatos.push_back(t);
            pesosCandidatos.push_back(pesos[t]);
        }
    }

    //sin candidatos hay contradicción
    if (candidatos.empty()) return -1;

    //sorteo ponderado: los patrones frecuentes salen más
    std::discrete_distribution<int> dist(pesosCandidatos.begin(), pesosCandidatos.end());
    int elegido = candidatos[dist(rng)];

    // dejar solo el elegido en el dominio y guardarlo en la grilla
    std::fill(dominios[y][x].begin(), dominios[y][x].end(), false);
    dominios[y][x][elegido] = true;
    grid[y][x] = elegido;

    return elegido;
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