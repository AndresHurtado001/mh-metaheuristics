extern "C" {
#include "cec17.h"
}
#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <map>

using namespace std;

// valores optimos de las funciones del cec17: 100 para f1, 200 para f2, etc.
double get_optimal_value(int func_id) {
    return func_id * 100.0;
}

// Función eliminada - CEC17 maneja automáticamente los porcentajes

// funcion para asegurar que las soluciones esten dentro de los limites
void clip(vector<double> &sol, double menor, double mayor) {
    for (auto &val : sol) {
        if (val < menor) {
            val = menor;
        }
        else if (val > mayor) {
            val = mayor;
        }
    }
}

/**
 * Implementacion del algoritmo Sine Cosine Algorithm (SCA)
 * 
 * @param sol solucion inicial (se modificara para la mejor solucion encontrada)
 * @param fitness valor de la funcion de la solucion (se actualizara)
 * @param maxevals numero maximo de evaluaciones
 * @param menor limite inferior del espacio de busqueda
 * @param mayor limite superior del espacio de busqueda
 * @param random generador de numeros aleatorios
 * 
 * Nota: CEC17 maneja automáticamente el seguimiento de progreso
 */
template <class Random>
void sinecosine_algorithm(vector<double> &sol, double &fitness, int maxevals, 
                         double menor, double mayor, Random &random) {
    const int dim = sol.size();
    const int tam_poblacion = 30; // tamano de la poblacion estandar para SCA
    
    // inicializar la poblacion
    vector<vector<double>> poblacion(tam_poblacion, vector<double>(dim));
    vector<double> fitness_values(tam_poblacion);
    
    // inicializacion aleatoria de la poblacion
    std::uniform_real_distribution<double> init_dist(menor, mayor);
    
    int evals = 0;
    
    // inicializar la poblacion y evaluar
    for (int i = 0; i < tam_poblacion && evals < maxevals; i++) {
        for (int j = 0; j < dim; j++) {
            poblacion[i][j] = init_dist(random);
        }
        fitness_values[i] = cec17_fitness(&poblacion[i][0]);
        evals++;
    }
    
    // encontrar la mejor solucion
    int best_idx = 0;
    for (int i = 1; i < tam_poblacion; i++) {
        if (fitness_values[i] < fitness_values[best_idx]) {
            best_idx = i;
        }
    }
    
    // actualizar la solucion inicial
    sol = poblacion[best_idx];
    fitness = fitness_values[best_idx];
    
    
    // parametros de SCA
    const double a = 2.0; // parametro de control
    
    // distribuciones aleatorias
    std::uniform_real_distribution<double> r_dist(0.0, 1.0);
    std::uniform_int_distribution<int> rand_pop_dist(0, tam_poblacion - 1);
    
    // bucle principal de SCA
    int it = 0;
    const int max_iteraciones = maxevals / tam_poblacion;
    
    while (evals < maxevals && it < max_iteraciones) {
        // actualizar un parametro linealmente desde 2 a 0
        double actual_a = a * (1.0 - (double)it / max_iteraciones);
        
        for (int i = 0; i < tam_poblacion && evals < maxevals; i++) {
            vector<double> nueva_solucion = poblacion[i];
            
            for (int j = 0; j < dim; j++) {
                // ecuaciones de actualizacion de posicion de SCA
                double r1 = actual_a * r_dist(random); // r1 disminuye linealmente desde 2a a 0
                double r2 = 2.0 * M_PI * r_dist(random); // r2 en [0, 2π]
                double r3 = r_dist(random); // r3 en [0, 1] para peso aleatorio
                double r4 = r_dist(random); // r4 en [0, 1] para seleccion de ecuacion
                
                // seleccionar aleatoriamente otra solucion de la poblacion
                int random_idx = rand_pop_dist(random);
                while (random_idx == i && tam_poblacion > 1) {
                    random_idx = rand_pop_dist(random);
                }
                
                // aplicar ecuaciones de SCA
                if (r4 < 0.5) {
                    // ecuacion seno
                    nueva_solucion[j] = poblacion[i][j] + r1 * sin(r2) * 
                                     abs(r3 * poblacion[best_idx][j] - poblacion[i][j]);
                } else {
                    // ecuacion coseno
                    nueva_solucion[j] = poblacion[i][j] + r1 * cos(r2) * 
                                     abs(r3 * poblacion[best_idx][j] - poblacion[i][j]);
                }
            }
            
            // aplicar limites
            clip(nueva_solucion, menor, mayor);
            
            // evaluar nueva solucion
            double nuevo_fitness = cec17_fitness(&nueva_solucion[0]);
            evals++;
            
            // reemplazar si es mejor
            if (nuevo_fitness < fitness_values[i]) {
                poblacion[i] = nueva_solucion;
                fitness_values[i] = nuevo_fitness;
                
                // actualizar la mejor solucion global
                if (nuevo_fitness < fitness) {
                    sol = nueva_solucion;
                    fitness = nuevo_fitness;
                    best_idx = i;
                }
            }
            
        }
        
        it++;
    }
}

int main() {
    // condiciones experimentales del CEC'2017 como se especifica
    const vector<int> dimensiones = {50};
    const int num_runs = 10; // T = 10 runs como se solicita
    const int num_functions = 30; // funciones 1-30
    
    cout << "Algoritmo Sine/Cosine (SCA) - Benchmark CEC'2017" << endl;
    cout << "Condiciones experimentales:" << endl;
    cout << "- " << num_runs << " ejecuciones independientes por funcion" << endl;
    cout << "- Dimensiones: 10, 30, 50" << endl;
    cout << "- Funciones: 1-30" << endl;
    cout << "- Max evaluaciones: 10000 * dimension" << endl;
    cout << "- Rango: [-100, 100]" << endl;
    cout << "- Medicion de error en: 1%, 2%, ..., 10%, 20%, ..., 100%" << endl;
    cout << "=================================================" << endl;
    
    // Crear directorio para resultados
    system("mkdir -p results_SCA");
    
    // Ya no necesitamos procesar milestones - CEC17 maneja todo automáticamente
    
    for (int dim : dimensiones) {
        cout << "\nProcessing dimension " << dim << "..." << endl;
        
        for (int funcid = 1; funcid <= num_functions; funcid++) {
            cout << "  Function F" << funcid << " (dim=" << dim << "):" << endl;
            
            // calcular el numero maximo de evaluaciones segun la especificacion
            int max_evals = 10000 * dim;
            
            // realizar T ejecuciones independientes con diferentes semillas
            for (int run = 0; run < num_runs; run++) {
                cout << "    Ejecucion " << setw(2) << (run + 1) << "/" << num_runs << "..." << flush;
                
                // IMPORTANTE: reiniciar CEC17 para cada run independiente
                cec17_init("SCA", funcid, dim);
                
                // semilla diferente para cada ejecucion
                int seed = 42 + run * 1000 + funcid * 100 + dim;
                std::mt19937 gen(seed);
                
                // inicializar solucion aleatoriamente
                vector<double> sol(dim);
                std::uniform_real_distribution<double> init_dist(-100.0, 100.0);
                for (int i = 0; i < dim; i++) {
                    sol[i] = init_dist(gen);
                }
                
                // evaluar la solucion inicial
                double fitness = cec17_fitness(&sol[0]);
                
                // aplicar el algoritmo SCA (restar 1 porque ya se uso 1 evaluacion)
                sinecosine_algorithm(sol, fitness, max_evals - 1, -100.0, 100.0, gen);
                
                // Error final para mostrar
                double final_error = fitness - get_optimal_value(funcid);
                cout << " Error final: " << scientific << setprecision(3) << final_error << endl;
            }
            
            // Simplemente renombrar el archivo generado por CEC17 para extract.py
            ostringstream cec_filename, final_filename;
            cec_filename << "results_SCA/results_" << funcid << "_" << dim << ".txt";
            final_filename << "results_SCA/" << funcid << "_" << dim << ".txt";
            
            // Renombrar archivo directamente en el mismo directorio - CEC17 ya tiene el formato correcto
            string move_cmd = "mv " + cec_filename.str() + " " + final_filename.str();
            system(move_cmd.c_str());
            
            cout << "    Archivo renombrado: " << final_filename.str() << endl;
            
            cout << "Todas las " << num_runs << " ejecuciones completadas para F" << funcid << endl;
        }
    }
    
    cout << "\nExperimento SCA completado!" << endl;
    cout << "Archivos generados en formato correcto para extract.py en results_SCA/" << endl;
    
    return 0;
} 