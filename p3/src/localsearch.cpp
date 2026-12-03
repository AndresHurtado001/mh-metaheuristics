#include "localsearch.h"
#include "greedysearch.h"
#include <algorithm>
#include <random>
#include <iostream>
#include <vector>
#include <iomanip>
#include <chrono>
#include "heuristicproblem.h"

using namespace std;

ResultMH LocalSearch::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
    
    tSolution current_solution = current;
    tFitness current_fitness = fitness;
    tSolution best_solution = current;
    tFitness best_fitness = fitness;

    int evaluations = 0;
    int vecinos_evaluados = 0;
    int max_evals = maxevals;

    int m = problem->getSolutionDomainRange().second;  // Número total de nodos

    while(evaluations < max_evals && vecinos_evaluados < 20) {
        
     
        vector<int> selected = current_solution;
        vector<int> not_selected;
        vector<bool> is_selected(m, false);

        for (int node : selected) is_selected[node] = true;
        for (int node = 0; node < m; ++node)
            if (!is_selected[node]) not_selected.push_back(node);

        if (selected.empty() || not_selected.empty())
            return ResultMH(current_solution, current_fitness, evaluations);

       

        std::shuffle(selected.begin(), selected.end(), std::mt19937(std::random_device()()));
        std::shuffle(not_selected.begin(), not_selected.end(), std::mt19937(std::random_device()()));

        for(size_t i = 0; i < selected.size(); ++i ) {
            for(size_t j = 0; j < not_selected.size(); ++j) {
                if (evaluations >= max_evals || vecinos_evaluados >= 20) break;

                int to_remove = selected[i];
                int to_add = not_selected[j];

                tSolution neighbor = current_solution;
                replace(neighbor.begin(), neighbor.end(), to_remove, to_add);

                tFitness neighbor_fitness = problem->fitness(neighbor);
                evaluations++;
                vecinos_evaluados++;
                

                if (neighbor_fitness > current_fitness) {
                    current_solution = neighbor;
                    current_fitness = neighbor_fitness;

                    if (current_fitness > best_fitness) {
                        best_solution = current_solution;
                        best_fitness = current_fitness;
                    }
                    //break;
                    //improved = true;
                }
            }
        }   
        
    }
    //cout << "Evaluaciones: " << evaluations << endl;
    return ResultMH(best_solution, best_fitness, evaluations);
}
