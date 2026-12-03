#include "greedysearch.h"
#include <algorithm>
#include <random.hpp>
#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>



using namespace std;


ResultMH GreedySearch::optimize(HeuristicProblem *problem, int maxevals) {

    int num_nodes = problem->getSolutionDomainRange().second;
    int evals = 0;
    tSolution solucion;  
    vector<tOption> candidatos(num_nodes);  //(inicialmente todos los nodos)

  
    for (size_t i = 0; i < num_nodes; i++) {
        candidatos[i] = i;
    }
    //int v0 = 35;
    int v0 = Random::get<int>(0, candidatos.size() - 1);

    //cout << "Inicial: " << v0 << endl;
    solucion.push_back(candidatos[v0]);  
    candidatos.erase(candidatos.begin() + v0); 

    while (solucion.size() < problem->getSolutionSize()) {

        // Calcular g(v) para cada nodo en candidatos
        vector<tHeuristic> heuristics = problem->heuristic(solucion, candidatos);
        tHeuristic max_heuristic_value = -std::numeric_limits<tHeuristic>::infinity();
        int best_node = -1;

        for (size_t i = 0; i < candidatos.size(); ++i) {
            if (heuristics[i] > max_heuristic_value) {  
                max_heuristic_value = heuristics[i];
                best_node = i;
            }
        }

        if (best_node != -1) {
            solucion.push_back(candidatos[best_node]);
            candidatos.erase(candidatos.begin() + best_node);
        }
    }

    tFitness fitness = problem->fitness(solucion);
    evals++;

    return ResultMH(solucion, fitness, evals);
}