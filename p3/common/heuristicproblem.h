#pragma once

#include "problem.h"
#include <vector>

using std::vector;

/**
 * Problem class to solve the given problem in metaheuristic.
 *
 * @author andres_hurtado
 * @version 1.0
 */
class HeuristicProblem : public Problem {
public:
  /**
   * This is heuristic for the problem
   */
  virtual vector<tHeuristic> heuristic(tSolution &current_sol, const vector<tOption> &new_option) = 0;
};
