#include <iostream>
#include <vector>
#include <random>
#include <omp.h>
#include <iomanip>

using namespace std;

int main() {
    int N;
    cout << "Ingrese el tamaño del arreglo (ej. 1000000): ";
    cin >> N;

    // Hilos disponibles
	//Se obtiene el numero maximo de hilos disponibles en el sistemam, se decidio meter este bloque de codigo aqui para que el usuario pueda decidir cuantos hilos usar antes de iniciar la suma paralela
	// y asi evitar que el usuario ingrese un numero mayor al disponible
    int maxThreads = omp_get_max_threads();
    cout << "\nHilos maximos disponibles en el sistema: " << maxThreads << endl;

    int userThreads;
    cout << "Ingrese el numero de hilos que quieres en esta prueba: ";
    cin >> userThreads;

    if (userThreads < 1) userThreads = 1;
    if (userThreads > maxThreads) userThreads = maxThreads;

    omp_set_num_threads(userThreads);

    vector<int> A(N), B(N), C_seq(N), C_par(N);
    vector<int> hilo_seq(N), hilo_par(N);

    
	//Se llenan los arreglos A y B con numeros aleatorios entre 0 y 99
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(0, 99);

    for (int i = 0; i < N; i++) {
        A[i] = dist(gen);
        B[i] = dist(gen);
    }

	//Se hace la suma secuencial de los arreglos para tener una referencia e identificar las mejoras de tiempo con la suma paralela
    double t0 = omp_get_wtime();
    for (int i = 0; i < N; i++) {
        C_seq[i] = A[i] + B[i];
        hilo_seq[i] = 0; // Siempre hilo 0
    }
    double t1 = omp_get_wtime();

	//Se hace lka suma paralela de los arreglos A y B utilizando OpenMP, este bloque de codigo es el que se beneficia del uso de multiples hilos por medio de la directiva #pragma omp parallel for
    double t2 = omp_get_wtime();
#pragma omp parallel for schedule(static)
    for (int i = 0; i < N; i++) {
        C_par[i] = A[i] + B[i];
        hilo_par[i] = omp_get_thread_num();
    }
    double t3 = omp_get_wtime();

	//Se presentan los resultados de tiempo y speedup, ademas de la validacion de los resultados entre la suma secuencial y paralela
    cout << fixed << setprecision(6);
    cout << "\n--- RESULTADOS DE TIEMPO ---\n";
    cout << "Hilos usados (paralelo): " << userThreads << endl;
    cout << "Tiempo secuencial : " << (t1 - t0) << " s\n";
    cout << "Tiempo paralelo   : " << (t3 - t2) << " s\n";
    if ((t3 - t2) > 0)
        cout << "Speedup           : " << (t1 - t0) / (t3 - t2) << "x\n";

	//se hace yba validacion de los resultados entre la suma secuencial y paralela para asegurar que ambos metodos producen los mismos resultados
    bool correcto = true;
    for (int i = 0; i < N; i++) {
        if (C_seq[i] != C_par[i]) {
            correcto = false;
            break;
        }
    }

    cout << "Validacion de resultados: "
        << (correcto ? "CORRECTA" : "ERROR") << endl;

	//Decidimos mostrar una muestra distribuida de 25 elementos para verificar visualmente los resultados, esto para evitar saturar la salida con demasiados datos
    int muestra = min(25, N);
    int paso = max(1, N / muestra);

    cout << "\n--- MUESTRA DISTRIBUIDA DE 25 ELEMENTOS ---\n";
    cout << "Idx |  A  |  B  | C_seq | H_seq | C_par | H_par\n";
    cout << "---------------------------------------------------\n";

    for (int k = 0; k < muestra; k++) {
        int i = k * paso;
        if (i >= N) break;

        cout << setw(3) << i << " | "
            << setw(3) << A[i] << " | "
            << setw(3) << B[i] << " | "
            << setw(5) << C_seq[i] << " | "
            << setw(5) << hilo_seq[i] << " | "
            << setw(5) << C_par[i] << " | "
            << setw(5) << hilo_par[i] << endl;
    }

    return 0;
}
