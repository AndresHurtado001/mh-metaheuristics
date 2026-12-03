#include "ils-es.h"
#include "enfriamientosimulado.h"
#include <random>
#include <algorithm>
#include <cmath>

using namespace std;

ResultMH ILS_ES::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
    int size = current.size();
    mt19937 rng(random_device{}());
    int evals = 1; // Contar la evaluación inicial del fitness

    // 1. Solución inicial aleatoria
    tSolution best_solution = current;
    tFitness best_fitness = fitness;

    // 2. Primera aplicación de Enfriamiento Simulado (equivalente a primera BL)
    EnfriamientoSimulado es;
    ResultMH result = es.optimize(problem, best_solution, best_fitness, 100);
    best_solution = result.solution;    
    best_fitness = result.fitness;
    evals += result.evaluations;

    // Bucle para las 9 aplicaciones restantes del ES (igual que ILS original)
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

        // 4. ES sobre la mutada (equivalente a BL sobre la mutada)
        if (!mutated.empty()) {
            tFitness mutated_fitness = problem->fitness(mutated);
            evals++; // Contar la evaluación del fitness de la solución mutada
            
            // Verificar evaluaciones restantes para el ES
            int remaining_evals = maxevals - evals;
            if (remaining_evals <= 0) break;
            
            int es_maxevals = min(100, remaining_evals);
            EnfriamientoSimulado es_iter;
            ResultMH es_result = es_iter.optimize(problem, mutated, mutated_fitness, es_maxevals);
            evals += es_result.evaluations;

            // 5. Criterio de aceptación: el mejor global (igual que ILS original)
            if (es_result.fitness > best_fitness) {
                best_solution = es_result.solution;
                best_fitness = es_result.fitness;
            }
        }

    }
    return ResultMH(best_solution, best_fitness, evals);
}
