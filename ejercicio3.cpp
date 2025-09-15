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

void multiplicacionBloques(int tam, vector<double>& tiempos)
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

    int bloque = 64; // Tamaño del bloque

    // Medir tiempo para multiplicación por bloques
    auto start = chrono::steady_clock::now();

    // Seis bucles anidados: bloques + multiplicación
    for (int ii = 0; ii < tam; ii += bloque)
    {
        for (int jj = 0; jj < tam; jj += bloque)
        {
            for (int kk = 0; kk < tam; kk += bloque)
            {
                for (int i = ii; i < min(ii + bloque, tam); ++i)
                {
                    for (int j = jj; j < min(jj + bloque, tam); ++j)
                    {
                        for (int k = kk; k < min(kk + bloque, tam); ++k)
                        {
                            C[i][j] += A[i][k] * B[k][j];
                        }
                    }
                }
            }
        }
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    tiempos.push_back(elapsed.count());
}

int main()
{
    vector<double> tiempos_clasica;
    vector<double> tiempos_bloques;
    vector<int> tamaños = {128, 256, 512, 1024};

    cout << "Ejecutando multiplicacion de matrices clasica y por bloques..." << endl;

    for (int tam : tamaños)
    {
        cout << "Probando matrices " << tam << "x" << tam << endl;
        multiplicacionClasica(tam, tiempos_clasica);
        multiplicacionBloques(tam, tiempos_bloques);
    }

    // Guardar resultados en CSV
    ofstream archivo("ejercicio3_datos.csv");
    archivo << "tamaño,clasica_ms,bloques_ms" << endl;

    for (int i = 0; i < tamaños.size(); ++i)
    {
        archivo << tamaños[i] << "x" << tamaños[i] << ","
                << tiempos_clasica[i] << ","
                << tiempos_bloques[i] << endl;
    }

    archivo.close();

    cout << "Resultados guardados en ejercicio3_datos.csv" << endl;
    cout << "La multiplicacion por bloques mejora la localidad de cache" << endl;

    return 0;
}