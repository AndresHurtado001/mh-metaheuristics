#include "bmb.h"
#include "localsearchsmall.h"
#include <algorithm>
#include <random.hpp>
#include <iostream>
#include <vector>
#include "heuristicproblem.h"
#include <chrono>
#include <iomanip>

using namespace std;

ResultMH BMB::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
    int num_iterations = 10; 
    tFitness best_fitness = fitness;
    tSolution best_solution = current;
    int evals = 1;
    int i = 0;
    while (i < num_iterations && evals < maxevals) {
        // 1. Generar solución aleatoria
        tSolution sol = problem->createSolution();
        tFitness fit = problem->fitness(sol);
        evals++;
        // 2. Aplicar búsqueda local
        LocalSearchSmall ls;
        ResultMH result = ls.optimize(problem, sol, fit, 100);
        evals += result.evaluations;
        // 3. Actualizar mejor solución
        if (result.fitness > best_fitness || i == 0) {
            best_fitness = result.fitness;
            best_solution = result.solution;
        }
        i++;
    }
    return ResultMH(best_solution, best_fitness, evals);
}

        

