#include <iostream>
#include <problem.h>
#include <random.hpp>
#include <string>
#include <util.h>
#include <map>
#include <iomanip>
#include <chrono>
#include <ctime>
//P1
#include "snimpproblem.h"
#include "randomsearch.h"
#include "greedysearch.h"
#include "localsearchp1.h"
#include "localsearchsmall.h"
//P2
/*
#include "agg-sinorden.h"
#include "agg-conorden.h"
#include "age-sinorden.h"
#include "age-conorden.h"
#include "am-(10,1.0).h"
#include "am-(10,0.1).h"
*/
#include "am-(10,0.1mej).h" //Mantenemos el mejor de la Práctica 2

//P3
#include "enfriamientosimulado.h"
#include "bmb.h"
#include "ils.h"
#include "ils-es.h"
#include "grasp-sibl.h"
#include "grasp-nobl.h"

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
   
    //p1
    RandomSearch rsearch = RandomSearch();
    GreedySearch rgreedy = GreedySearch();
    LocalSearchSmall rlsmall = LocalSearchSmall();
    LocalSearchP1 rlocalsearchp1 = LocalSearchP1();
    
    //p2
    /**
    AGGSinOrden agg_sinorden = AGGSinOrden();
    AGGConOrden agg_conorden = AGGConOrden();
    AGESinOrden age_sinorden = AGESinOrden();  
    AGEConOrden age_conorden = AGEConOrden();
    AM1010 am1 = AM1010();
    AM1001 am2 = AM1001();
    */
    AM1001mej am3 = AM1001mej();
    
    //p3
    EnfriamientoSimulado enfriamiento = EnfriamientoSimulado();
    BMB bmb = BMB();
    ILS ils = ILS();
    ILS_ES ils_es = ILS_ES();
    GRASP_SIBL grasp_sibl = GRASP_SIBL();
    GRASP_NOBL grasp_nobl = GRASP_NOBL();
    
    vector<pair<string, SnimpProblem>> problemas = {
        make_pair("ca-GrQc", SnimpProblem("data/ca-GrQc.txt", k)),
        make_pair("p2p-Gnutella05", SnimpProblem("data/p2p-Gnutella05.txt", k)),
        make_pair("p2p-Gnutella08", SnimpProblem("data/p2p-Gnutella08.txt", k)),
        make_pair("p2p-Gnutella25", SnimpProblem("data/p2p-Gnutella25.txt", k))
    };
 
    vector<pair<string, MH *>> algoritmos = {
        make_pair("RandomSearch", &rsearch),
        make_pair("Greedy", &rgreedy),
        make_pair("LocalSearch", &rlocalsearchp1),
        //make_pair("LSSmall", &rlsmall),
        //make_pair("AGG-sinorden", &agg_sinorden),
        //make_pair("AGG-conorden", &agg_conorden),
        //make_pair("AGE-sinorden", &age_sinorden),
        //make_pair("AGE-conorden", &age_conorden),
        //make_pair("AM(10,1.0)", &am1),
        //make_pair("AM(10,0.1)", &am2),
        make_pair("AM(10,0.1mej)", &am3),
        
        make_pair("ES", &enfriamiento), 
        make_pair("BMB", &bmb),
        make_pair("ILS", &ils),
        make_pair("ILS-ES", &ils_es),
        make_pair("GRASP-SIBL", &grasp_sibl),
        make_pair("GRASP-NOBL", &grasp_nobl)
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
                
                //cout << "Ejecución " << (i+1) << " (semilla: " << seeds[i] << ")" << endl;
                
                
                auto start_time = chrono::high_resolution_clock::now();
                
                MH *mh = algoritmo.second;
                ResultMH result = mh->optimize(problem, 1000);
                
                cout << fixed << setprecision(6);
                auto end_time = chrono::high_resolution_clock::now();
                
                std::chrono::duration<double> tiempo = end_time - start_time;
                
            
                ResultMH resultado(result.solution,result.fitness,result.evaluations);
                resultados[problema.first][algoritmo.first].push_back(resultado);
                /*
                cout << "  Solución: " << result.solution << endl;
                cout << "  Fitness: " << result.fitness << endl;
                cout << "  Evaluaciones: " << result.evaluations << endl;
                cout << "  Tiempo: " << tiempo.count() << endl;
                */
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
            string nombre_alg = algoritmo.first;
            
            if (resultados[problema.first].find(nombre_alg) != resultados[problema.first].end() && 
                !resultados[problema.first][nombre_alg].empty()) {
                vector<ResultMH>& resultadosAlg = resultados[problema.first][nombre_alg];
                
                double sum_fitness = 0;
                for (auto& r : resultadosAlg) {
                    sum_fitness += r.fitness;
                }
                double media_fitness = sum_fitness / NUM_EJECUCIONES;
                
                cout << setw(15) << fixed << setprecision(2) << media_fitness;
            } else {
                cout << setw(15) << "N/A";
            }
        }
        cout << endl;
    }
    
    return 0;
}