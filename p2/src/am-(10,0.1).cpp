// AGGConOrden.cpp
#include <random.hpp>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_set>
#include <unordered_map>

#include "heuristicproblem.h"

#include "localsearch.h"
#include "localsearchsmall.h"
#include "localsearchp1.h"

#include "am-(10,0.1).h"
#include "funciones.h"



using namespace std;

ResultMH AM1001::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
  
    vector<tSolution> poblacion = inicializarPoblacion(problem, tam_poblacion);

    // Evaluar población inicial
    vector<tFitness> fitness_values;
    for (const auto& solution : poblacion) {
        fitness_values.push_back(problem->fitness(solution));
    }

    int evaluaciones = static_cast<int>(poblacion.size());
    int generaciones = 0;  // Contador de generaciones

    // Encontrar el mejor individuo de la población inicial
    auto best_it = max_element(fitness_values.begin(), fitness_values.end());
    int best_idx = distance(fitness_values.begin(), best_it);
    tSolution best_solution = poblacion[best_idx];
    tFitness best_fitness = fitness_values[best_idx];

    int cruces_esperados = static_cast<int>(ceil(prob_cruce * tam_poblacion / 2.0));
    int mutaciones_esperadas = static_cast<int>(ceil(prob_mutacion * tam_poblacion));

    while (evaluaciones < maxevals) {
        generaciones++;

        vector<tSolution> padres = operadorSeleccion(poblacion, fitness_values, tam_poblacion);

        vector<tSolution> descendencia;
        for (int i = 0; i < tam_poblacion; i += 2) {

            if (i / 2 < cruces_esperados && i + 1 < tam_poblacion) {
                pair<tSolution, tSolution> hijos = operadorCruceReparacion(padres[i], padres[i + 1], problem);

                descendencia.push_back(hijos.first);
                descendencia.push_back(hijos.second);
            } else {
                descendencia.push_back(padres[i]);
                if (i + 1 < tam_poblacion) {
                    descendencia.push_back(padres[i + 1]);
                }
            }
        }

        for (int i = 0; i < mutaciones_esperadas; i++) {
            int idx = Random::get<int>(0, tam_poblacion - 1);
            operadorMutacion(descendencia[idx], problem);
        }

        vector<tFitness> fitness_descendencia;

        for (const auto& solution : descendencia) {
            if (evaluaciones >= maxevals) break;
            tFitness fit = problem->fitness(solution);
            fitness_descendencia.push_back(fit);
            evaluaciones++;

            if (fit > best_fitness) {
                best_solution = solution;
                best_fitness = fit;
            }
        }

        if (generaciones % 10 == 0) {
            for (int i = 0; i < (int)descendencia.size(); ++i) {
                if (Random::get<double>(0.0, 1.0) > 0.1) continue; // Probabilidad 0.1

                if (evaluaciones >= maxevals) break;

                int bl_maxevals = maxevals - evaluaciones;

                if (bl_maxevals <= 0) break;
                
                tSolution sol_mejorada = descendencia[i];

                LocalSearch ls = LocalSearch();
                MHTrayectory *mh = &ls;
                ResultMH result = mh->optimize(problem, sol_mejorada, fitness_descendencia[i], bl_maxevals);
                
                tFitness new_fit = result.fitness;
                evaluaciones += result.evaluations;
                sol_mejorada = result.solution;

                fitness_descendencia[i] = new_fit;
                descendencia[i] = sol_mejorada;
                if (evaluaciones >= maxevals) break;
            }
        }

        auto new_best_it = max_element(fitness_descendencia.begin(), fitness_descendencia.end());
        int new_best_idx = distance(fitness_descendencia.begin(), new_best_it);

        if (fitness_descendencia[new_best_idx] < best_fitness) {

            auto worst_it = min_element(fitness_descendencia.begin(), fitness_descendencia.end());
            int worst_idx = distance(fitness_descendencia.begin(), worst_it);

            descendencia[worst_idx] = best_solution;
            fitness_descendencia[worst_idx] = best_fitness;
        }

        poblacion = descendencia;
        fitness_values = fitness_descendencia;
    }

    return ResultMH(best_solution, best_fitness, evaluaciones);
}
