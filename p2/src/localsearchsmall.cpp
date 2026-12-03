#include "localsearchsmall.h"
#include <algorithm>
#include <random.hpp>
#include <iostream>
#include <vector>
#include "heuristicproblem.h"
#include <chrono>
#include <iomanip>

using namespace std;


ResultMH LocalSearchSmall::optimize(Problem *problem,const tSolution &current,tFitness fitness,int maxevals) {
    
    tSolution current_solution = current;
    tFitness current_fitness = fitness;
    tSolution best_solution = current;
    tFitness best_fitness = fitness;
    
    int no_improvement = 0;
    int evaluations = 1;


    while (evaluations < maxevals ) {
        if(no_improvement  >= 20)break;
      
        vector<int> selected = current_solution;
        vector<int> not_selected;
        vector<bool> is_selected(problem->getSolutionDomainRange().second, false);
        
        for (int node : selected) {
            is_selected[node] = true;
        }
        for (int node = 0; node < is_selected.size(); node++) {
            if (!is_selected[node]) {
                not_selected.push_back(node);
            }
        }

        if (selected.empty() || not_selected.empty()) {
            break;
        }
    
        bool improved = false;
        
        std::shuffle(selected.begin(), selected.end(), std::mt19937(std::random_device()()));
        std::shuffle(not_selected.begin(), not_selected.end(), std::mt19937(std::random_device()()));
        
        
        for (size_t i = 0; i < selected.size() && !improved; i++) {
            for (size_t j = 0; j < not_selected.size() && !improved; j++) {
                
                if (evaluations >= maxevals || no_improvement >= 20) break;
                
                int to_remove = selected[i];
                int to_add = not_selected[j];

                tSolution neighbor = current_solution;
                replace(neighbor.begin(), neighbor.end(), to_remove, to_add);
                    
                tFitness neighbor_fitness = problem->fitness(neighbor);
                evaluations++;

                if (neighbor_fitness > current_fitness) {
                    current_solution = neighbor;
                    current_fitness = neighbor_fitness;
                    
                    if (current_fitness > best_fitness) {
                        best_solution = current_solution;
                        best_fitness = current_fitness;
                        improved = true;
                        no_improvement = 0;
                    }
                    
                }
                if (!improved) {
                    no_improvement++;
                    //break;
                }
            }
        }
        
    }
    //std::cout << "Evaluations: " << evaluations << std::endl;
    return ResultMH(best_solution, best_fitness, evaluations);
}