#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>

using namespace std;

void analizarClasico(int tam, vector<double>& tiempos)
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

    cout << "Analizando algoritmo clasico " << tam << "x" << tam << ":" << endl;
    cout << "- Matriz A: acceso por filas (buena localidad)" << endl;
    cout << "- Matriz B: acceso por columnas (mala localidad)" << endl;
    cout << "- Matriz C: reutilizacion temporal" << endl;

    // Medir tiempo para multiplicacion cl�sica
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

    cout << "Tiempo: " << elapsed.count() << " ms" << endl;
}

void analizarBloques(int tam, vector<double>& tiempos)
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

    cout << "Analizando algoritmo por bloques " << tam << "x" << tam << ":" << endl;
    cout << "- Bloque A: cargado una vez, usado " << bloque << " veces" << endl;
    cout << "- Bloque B: cargado una vez, usado " << bloque << " veces" << endl;
    cout << "- Bloque C: permanece en cache durante procesamiento" << endl;

    // Medir tiempo para multiplicacion por bloques
    auto start = chrono::steady_clock::now();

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

    auto end = chrono::steady_clock::now();
    chrono::duration<double, milli> elapsed = end - start;
    tiempos.push_back(elapsed.count());

    cout << "Tiempo: " << elapsed.count() << " ms" << endl;
}

int main()
{
    vector<double> tiempos_clasica;
    vector<double> tiempos_bloques;
    vector<int> tamanos = {256, 512, 1024};

    cout << "EJERCICIO 4 - ANALISIS DE MOVIMIENTO DE DATOS" << endl;
    cout << "=============================================" << endl;

    for (int tam : tamanos)
    {
        cout << "\n=== MATRICES " << tam << "x" << tam << " ===" << endl;

        analizarClasico(tam, tiempos_clasica);
        cout << endl;
        analizarBloques(tam, tiempos_bloques);

        // Calcular accesos a memoria
        long long accesos_clasico = (long long)tam * tam * tam * 2; // A[i][k] + B[k][j]
        long long accesos_bloques = accesos_clasico; // Mismos accesos, mejor localidad

        cout << "\nAccesos a memoria: " << accesos_clasico << endl;
        cout << "Cache misses estimados (clasico): " << accesos_clasico / 8 << endl;
        cout << "Cache misses estimados (bloques): " << accesos_clasico / 64 << endl;
    }

    // Guardar resultados en CSV
    ofstream archivo("ejercicio4_datos.csv");
    archivo << "tamano,clasica_ms,bloques_ms,complejidad" << endl;

    for (int i = 0; i < tamanos.size(); ++i)
    {
        archivo << tamanos[i] << "x" << tamanos[i] << ","
                << tiempos_clasica[i] << ","
                << tiempos_bloques[i] << ","
                << "O(n3)" << endl;
    }

    archivo.close();

    cout << "\nResultados guardados en ejercicio4_datos.csv" << endl;
    cout << "Ambos algoritmos tienen complejidad O(n3)" << endl;

    return 0;
}