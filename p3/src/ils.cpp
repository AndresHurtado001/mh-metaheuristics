#include "ils.h"
#include "localsearchsmall.h"
#include <random>
#include <algorithm>
#include <cmath>

using namespace std;

ResultMH ILS::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
    int size = current.size();
    LocalSearchSmall ls;
    mt19937 rng(random_device{}());
    int evals = 1;

    // 1. Solución inicial aleatoria
    tSolution best_solution = current;
    tFitness best_fitness = fitness;

    // 2. Primera BL
    int bl_inicial_evals = min(100, maxevals - evals);
    ResultMH result = ls.optimize(problem, best_solution, best_fitness, bl_inicial_evals);
    best_solution = result.solution;
    best_fitness = result.fitness;
    evals += result.evaluations;

    for (int iter = 1; iter < 10 && evals < maxevals; ++iter) {
        // 3. Mutación sobre la mejor solución encontrada
        tSolution mutated = best_solution;
        vector<int> indices(size);
        iota(indices.begin(), indices.end(), 0);
        shuffle(indices.begin(), indices.end(), rng);

        // Mutar al menos el 20% de los valores, mínimo 2 (operador brusco)
        int num_changes = max(2, (int)ceil(0.2 * size));

        // Construir conjunto de valores no elegidos
        int domain_start = problem->getSolutionDomainRange().first;
        int domain_end = problem->getSolutionDomainRange().second;
        vector<bool> is_selected(domain_end, false);

        for (int v : mutated) is_selected[v] = true;

        vector<int> not_selected;

        for (int v = domain_start; v < domain_end; ++v)
            if (!is_selected[v]) not_selected.push_back(v);

        shuffle(not_selected.begin(), not_selected.end(), rng);

        for (int i = 0; i < num_changes && i < indices.size() && i < not_selected.size(); ++i) {
            mutated[indices[i]] = not_selected[i];
        }

        // 4. BL sobre la mutada
        
        if (!mutated.empty()) {
            tFitness mutated_fitness = problem->fitness(mutated);
            evals++; // Contar la evaluación del fitness de la solución mutada
            
            // Verificar evaluaciones restantes para la BL
            int remaining_evals = maxevals - evals;
            if (remaining_evals <= 0) break;
            
            int bl_maxevals = min(100, remaining_evals);
            ResultMH result_mut = ls.optimize(problem, mutated, mutated_fitness, bl_maxevals);
            evals += result_mut.evaluations;

            // 5. Criterio de aceptación: el mejor global
            if (result_mut.fitness > best_fitness) {
                best_solution = result_mut.solution;
                best_fitness = result_mut.fitness;
            }
        }
    }
    return ResultMH(best_solution, best_fitness, evals);
}
