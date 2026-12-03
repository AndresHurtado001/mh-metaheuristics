#include <randomsearch.h>
#include <chrono>
#include <iomanip>
#include <iostream>

using namespace std;

ResultMH RandomSearch::optimize(HeuristicProblem *problem, int maxevals) {
    auto inicio = std::chrono::high_resolution_clock::now();
    assert(maxevals > 0);
    tSolution best;
    tFitness best_fitness = -1;
  
    for (int i = 0; i < maxevals; i++) {
      tSolution solution = problem->createSolution();
      tFitness fitness = problem->fitness(solution);
  
      if (fitness > best_fitness || best_fitness < 0) {
        best = solution;
        best_fitness = fitness;
      }
    }

    auto fin = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> tiempo = fin - inicio;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Tiempo de ejecución: " << tiempo.count() << " segundos\n";
    return ResultMH(best, best_fitness, maxevals);
  }
  
