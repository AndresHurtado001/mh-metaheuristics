#include <randomsearch.h>
#include <chrono>
#include <iomanip>
#include <iostream>

using namespace std;

ResultMH RandomSearch::optimize(HeuristicProblem *problem, int maxevals) {
    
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

  
    return ResultMH(best, best_fitness, maxevals);
  }
  
