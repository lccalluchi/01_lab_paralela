#include <iostream>
#include <vector>

using namespace std;

void multiplicacionClasica(int tam)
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

    cout << "Ejecutando algoritmo clasico " << tam << "x" << tam << endl;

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

    cout << "Algoritmo clasico completado" << endl;
}

void multiplicacionBloques(int tam)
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

    int bloque = 64;

    cout << "Ejecutando algoritmo por bloques " << tam << "x" << tam << endl;

    // Seis bucles anidados: bloques + multiplicacion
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

    cout << "Algoritmo por bloques completado" << endl;
}

int main()
{
    int tam = 512;

    cout << "EJERCICIO 5 - ANALISIS CON VALGRIND" << endl;
    cout << "====================================" << endl;

    cout << "\n=== ALGORITMO CLASICO ===" << endl;
    multiplicacionClasica(tam);

    cout << "\n=== ALGORITMO POR BLOQUES ===" << endl;
    multiplicacionBloques(tam);

    cout << "\nPara analizar con valgrind:" << endl;
    cout << "valgrind --tool=cachegrind ./ejercicio5" << endl;

    return 0;
}