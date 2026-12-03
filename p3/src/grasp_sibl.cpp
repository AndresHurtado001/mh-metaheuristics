#include "grasp-sibl.h"
#include "funciones.h"
#include "heuristicproblem.h"
#include "funciones.h"
#include <random>
#include <algorithm>
#include <cmath>
#include "localsearchsmall.h"

using namespace std;

// GRASP-SIBL: Construcción + búsqueda local tras cada solución
ResultMH GRASP_SIBL::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {

    int max_soluciones = 10;
    HeuristicProblem* hproblem = dynamic_cast<HeuristicProblem*>(problem);

    mt19937 rng(random_device{}());
    int evals = 0;
    tSolution best_sol;
    tFitness best_fit = 0.0;

    for (int iter = 0; iter < max_soluciones; ++iter) {
        // Construcción
        tSolution sol = construir_solucion_grasp(hproblem, rng);
        tFitness fit = problem->fitness(sol);
        evals++;
   
        LocalSearchSmall ls;
        ResultMH local_result = ls.optimize(problem, sol, fit, 100);
        sol = local_result.solution;
        fit = local_result.fitness;
        evals += local_result.evaluations;

        if (fit > best_fit || iter == 0) {
            best_fit = fit;
            best_sol = sol;
        }
    }

    return ResultMH(best_sol, best_fit, evals);
}
