#include <iostream>
#include <problem.h>
#include <random.hpp>
#include <string>
#include <util.h>
#include <map>
#include "snimpproblem.h"
#include "randomsearch.h"
#include "greedysearch.h"
#include "localsearch.h"
#include "localsearchsmall.h"
#include <iomanip>
#include <chrono>
#include <ctime>

using namespace std;
using namespace std::chrono;

long int current_seed = 0;
long int get_seed() {
    return current_seed;
}

int main(int argc, char *argv[]) {
    vector <int> seeds(5);

    if (argc < 2 || argc > 6) { 
        cout << "Uso ./main <semilla1> <semilla2> <semilla3> <semilla4> <semilla5>" << endl;
        cout << "Ejecutando con semillas actuales (5): 32, 123, 456, 789, 42" << endl;
        seeds = {32, 123, 456, 789, 42};

    }
    else {
        for (int i = 1; i < argc; i++) {
            seeds[i - 1] = atoi(argv[i]);
        }
    }
    const int NUM_EJECUCIONES = 5;
    const int k = 10;
    //vector<long int> seeds = {32, 123, 456, 789, 42}; //semillas que vamos a usar para cada ejecución
    
    RandomSearch ralg = RandomSearch();
    GreedySearch rgreedy = GreedySearch();
    LocalSearch rlocalsearch = LocalSearch();
    LocalSearchSmall rlsmall = LocalSearchSmall();
    

    vector<pair<string, SnimpProblem>> problemas = {
        make_pair("ca-GrQc", SnimpProblem("data/ca-GrQc.txt", k)),
        make_pair("p2p-Gnutella05", SnimpProblem("data/p2p-Gnutella05.txt", k)),
        make_pair("p2p-Gnutella08", SnimpProblem("data/p2p-Gnutella08.txt", k)),
        make_pair("p2p-Gnutella25", SnimpProblem("data/p2p-Gnutella25.txt", k))
    };
 
    vector<pair<string, MH *>> algoritmos = {
        make_pair("RandomSearch", &ralg),
        make_pair("Greedy", &rgreedy),
        make_pair("LocalSearch", &rlocalsearch),
        make_pair("LocalSearchSmall", &rlsmall)
    };
    
    map<string, map<string, vector<ResultMH>>> resultados;
    
    for (auto& problema : problemas) {
        cout << "================================================================" << endl;
        cout << "Grafo: " << problema.first << endl;
        cout << "================================================================" << endl;
        
        Problem *problem = dynamic_cast<Problem *>(&problema.second);
        
        for (auto& algoritmo : algoritmos) {
            cout << "\n-------------------------------------------------------------------" << endl;
            cout << "Algoritmo: " << algoritmo.first << endl;
            cout << "-------------------------------------------------------------------" << endl;

            double tiempo_actual = 0;
          
            for (int i = 0; i < NUM_EJECUCIONES; i++) {
          
                Random::seed(seeds[i]);
                current_seed = seeds[i];
                
                cout << "Ejecución " << (i+1) << " (semilla: " << seeds[i] << ")" << endl;
                
                
                auto start_time = chrono::high_resolution_clock::now();
                
                MH *mh = algoritmo.second;
                ResultMH result = mh->optimize(problem, 1000);
                
                cout << fixed << setprecision(6);
                auto end_time = chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> tiempo = end_time - start_time;
                
            
                ResultMH resultado(result.solution,result.fitness,result.evaluations);
                resultados[problema.first][algoritmo.first].push_back(resultado);
            
                cout << "  Solución: " << result.solution << endl;
                cout << "  Fitness: " << result.fitness << endl;
                cout << "  Evaluaciones: " << result.evaluations << endl;
                cout << "  Tiempo: " << tiempo.count() << endl;

               tiempo_actual = tiempo.count();
                
            }
            
            vector<ResultMH>& resultadosAlg = resultados[problema.first][algoritmo.first];
        
            tFitness sum_fitness = 0, sum_evaluaciones = 0;
            double sum_tiempo = 0;
            tFitness min_fitness = resultadosAlg[0].fitness;
            tFitness max_fitness = resultadosAlg[0].fitness;
            
            for (auto& r : resultadosAlg) {
                sum_fitness += r.fitness;
                sum_evaluaciones += r.evaluations;
                sum_tiempo += tiempo_actual;
                
                min_fitness = min(min_fitness, r.fitness);
                max_fitness = max(max_fitness, r.fitness);
            }
            
            double media_tiempo = sum_tiempo /  NUM_EJECUCIONES;
            double media_fitness = sum_fitness / NUM_EJECUCIONES;
            double media_evaluaciones = sum_evaluaciones / NUM_EJECUCIONES;

            double sum_varianza = 0;
            for (auto& r : resultadosAlg) {
                sum_varianza += pow(r.fitness - media_fitness, 2);
            }
            double desviacion_fitness = sqrt(sum_varianza / NUM_EJECUCIONES);
            
            
            cout << "\nResumen para " << algoritmo.first << " en " << problema.first << ":" << endl;
            cout << "  Media Fitness: " << media_fitness << endl;
            cout << "  Min Fitness: " << min_fitness << endl;
            cout << "  Max Fitness: " << max_fitness << endl;
            cout << "  Desviación Típica Fitness: " << desviacion_fitness << endl;
            cout << "  Media Evaluaciones: " << media_evaluaciones << endl;
            cout << "  Media Tiempo (segundos): " << media_tiempo << endl;
        
        }
    }
    
    cout << "\n================================================================" << endl;
    cout << "TABLA DE RESULTADOS GLOBALES" << endl;
    cout << "================================================================" << endl;
    
    cout << left << setw(20) << "Problema";
    for (auto& algoritmo : algoritmos) {
        cout << setw(15) << algoritmo.first;
    }
    cout << endl;
    
    for (auto& problema : problemas) {
        cout << left << setw(20) << problema.first;
        
        for (auto& algoritmo : algoritmos) {
            vector<ResultMH>& resultadosAlg = resultados[problema.first][algoritmo.first];
            
            double sum_fitness = 0;
            for (auto& r : resultadosAlg) {
                sum_fitness += r.fitness;
            }
            double media_fitness = sum_fitness / NUM_EJECUCIONES;
            
            cout << setw(15) << fixed << setprecision(2) << media_fitness;
        }
        cout << endl;
    }
    
    return 0;
}