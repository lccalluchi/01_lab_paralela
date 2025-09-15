#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>

using namespace std;

void multiplicacionClasica(int tam, vector<double>& tiempos)
{
    vector<vector<double>> A(tam, vector<double>(tam));
    vector<vector<double>> B(tam, vector<double>(tam));
    vector<vector<double>> C(tam, vector<double>(tam));

    // Inicializar matrices A y B
    for (int i = 0; i < tam; ++i)
    {
        for (int j = 0; j < tam; ++j)
        {
            A[i][j] = i + j;
            B[i][j] = i * j + 1;
            C[i][j] = 0;
        }
    }

    // Medir tiempo para multiplicación clásica
    auto start = chrono::steady_clock::now();

    // Triple bucle anidado: C = A * B
    for (int i = 0; i < tam; ++i)
    {
        for (int j = 0; j < tam; ++j)
        {
            for (int k = 0; k < tam; ++k)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    tiempos.push_back(elapsed.count());
}

int main()
{
    vector<double> tiempos;
    vector<int> tamaños = {64, 128, 256, 512};

    cout << "Ejecutando multiplicacion de matrices clasica..." << endl;

    for (int tam : tamaños)
    {
        cout << "Probando matrices " << tam << "x" << tam << endl;
        multiplicacionClasica(tam, tiempos);
    }

    // Guardar resultados en CSV
    ofstream archivo("ejercicio2_datos.csv");
    archivo << "tamaño,tiempo_ms" << endl;

    for (int i = 0; i < tamaños.size(); ++i)
    {
        archivo << tamaños[i] << "x" << tamaños[i] << "," << tiempos[i] << endl;
    }

    archivo.close();

    cout << "Resultados guardados en ejercicio2_datos.csv" << endl;
    cout << "La complejidad es O(n³) - el tiempo crece cubicamente" << endl;

    return 0;
}