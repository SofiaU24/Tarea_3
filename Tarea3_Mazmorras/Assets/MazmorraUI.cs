using System.Runtime.InteropServices;
using UnityEngine;

// Pide el mapa a C++ y lo dibuja
public class MazmorraUI : MonoBehaviour
{
    [DllImport("MazmorraDLL")]
    static extern int GenerarMapa(int[] salida, int lado, uint semilla, out int numPatrones);

    const int Lado = 24;
    Texture2D textura;
    string mensaje = "";

    void Start() { Generar(); }

    void Generar()
    {
        int[] mapa = new int[Lado * Lado]; // C++ llena este arreglo
        uint semilla = (uint)Random.Range(0, 1000000);
        int reinicios = GenerarMapa(mapa, Lado, semilla, out int patrones);
        mensaje = $"Patrones: {patrones} | Reinicios: {reinicios}";
        if (reinicios < 0) return; // no se pudo generar

        if (textura != null) Destroy(textura);
        textura = new Texture2D(Lado, Lado);
        textura.filterMode = FilterMode.Point; // píxeles nítidos

        for (int y = 0; y < Lado; y++)
            for (int x = 0; x < Lado; x++)
            {
                int v = mapa[y * Lado + x];
                Color color = v == 0 ? Color.black : v == 1 ? Color.white : Color.red;
                textura.SetPixel(x, Lado - 1 - y, color); // la fila 0 va arriba
            }
        textura.Apply();
    }

    void OnGUI()
    {
        if (GUI.Button(new Rect(10, 10, 150, 30), "Generar")) Generar();
        GUI.Label(new Rect(10, 45, 480, 25), mensaje);
        if (textura != null) GUI.DrawTexture(new Rect(10, 75, 480, 480), textura);
    }
}
