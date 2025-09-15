#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>

using namespace std;

void rowByRow(int MAX, vector<double>& tiempos)
{
    vector<vector<double>> A(MAX, vector<double>(MAX));
    vector<double> x(MAX);
    vector<double> y(MAX);

    // Inicializar A y x, y asignar y = 0
    for (int i = 0; i < MAX; ++i)
    {
        for (int j = 0; j < MAX; ++j)
        {
            A[i][j] = i + j;
        }
        x[i] = i;
        y[i] = 0;
    }

    // Medir tiempo en milisegundos para fila por fila con steady_clock
    auto start = chrono::steady_clock::now();

    for (int i = 0; i < MAX; ++i)
    {
        for (int j = 0; j < MAX; ++j)
        {
            y[i] += A[i][j] * x[j];
        }
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start; // Tiempo en milisegundos
    tiempos.push_back(elapsed.count()); // Guardar el tiempo en milisegundos
}

void columnByColumn(int MAX, vector<double>& tiempos)
{
    vector<vector<double>> A(MAX, vector<double>(MAX));
    vector<double> x(MAX);
    vector<double> y(MAX);

    // Inicializar A y x, y asignar y = 0
    for (int i = 0; i < MAX; ++i)
    {
        for (int j = 0; j < MAX; ++j)
        {
            A[i][j] = i + j;
        }
        x[i] = i;
        y[i] = 0;
    }

    // Medir tiempo en milisegundos para columna por columna con steady_clock
    auto start = chrono::steady_clock::now();

    for (int j = 0; j < MAX; ++j)
    {
        for (int i = 0; i < MAX; ++i)
        {
            y[i] += A[i][j] * x[j];
        }
    }

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start; // Tiempo en milisegundos
    tiempos.push_back(elapsed.count()); // Guardar el tiempo en milisegundos
}

int main()
{
    vector<double> tiempos_fila;
    vector<double> tiempos_columna;
    vector<int> tamaños = {100, 200, 300, 400, 500, 600, 700, 800, 900, 1000};

    cout << "Ejecutando pruebas..." << endl;

    for (int tam : tamaños)
    {
        cout << "Probando tamaño: " << tam << "x" << tam << endl;

        rowByRow(tam, tiempos_fila);
        columnByColumn(tam, tiempos_columna);
    }

    // Guardar resultados en CSV
    ofstream archivo("ejercicio1_datos.csv");
    archivo << "tamaño,fila_por_fila,columna_por_columna" << endl;

    for (int i = 0; i < tamaños.size(); ++i)
    {
        archivo << tamaños[i] << "," << tiempos_fila[i] << "," << tiempos_columna[i] << endl;
    }

    archivo.close();

    cout << "Resultados guardados en ejercicio1_datos.csv" << endl;
    cout << "Fila por fila es mas rapido por la localidad de cache" << endl;

    return 0;
}