using System.Runtime.InteropServices; // necesario para DllImport
using UnityEngine;

public class PruebaDLL : MonoBehaviour
{
    // Mismo nombre y parámetros que en C++ (sin ".dll")
    [DllImport("MazmorraDLL")]
    static extern int Sumar(int a, int b);

    void Start()
    {
        // Llama a la función de C++ y muestra el resultado
        Debug.Log("Resultado desde C++: " + Sumar(2, 3));
    }
}
