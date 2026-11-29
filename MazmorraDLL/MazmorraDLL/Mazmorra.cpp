#include "pch.h" // siempre primero
#include "WFC.h"

// Función que llama Unity. Llena 'salida': 0 = muro, 1 = piso, -1 = sin resolver.
// Retorna la cantidad de reinicios, o -1 si no pudo generar.
extern "C" __declspec(dllexport) int GenerarMapa(int* salida, int lado,
    unsigned int semilla, int* numPatrones) {
    // Mazmorra de ejemplo: # = muro, . = piso
    const std::vector<std::string> muestra = {
        "################",
        "#.....##########",
        "#.....##########",
        "#.....#.....####",
        "#...........####",
        "#.....#.....####",
        "###.###.....####",
        "###.######.#####",
        "###.######.#####",
        "#.....###.....##",
        "#.....###.....##",
        "#.............##",
        "#.....###.....##",
        "################"
    };

    WFC wfc(muestra, semilla);
    *numPatrones = wfc.numPatrones();
    if (!wfc.resolver(lado, 50)) return -1;

    for (int y = 0; y < lado; ++y) {
        for (int x = 0; x < lado; ++x) {
            char c = wfc.celdaFinal(x, y);
            salida[y * lado + x] = c == '#' ? 0 : (c == '.' ? 1 : -1);
        }
    }
    return wfc.numReinicios();
}