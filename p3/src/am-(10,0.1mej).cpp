// AGGConOrden.cpp
#include <random.hpp>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_set>
#include <unordered_map>

#include "heuristicproblem.h"
#include "localsearch.h"
#include "am-(10,0.1mej).h"
#include "funciones.h"


using namespace std;


ResultMH AM1001mej::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
  
    vector<tSolution> poblacion = inicializarPoblacion(problem,tam_poblacion);

    // Evaluar población inicial
    vector<tFitness> fitness_values;
    for (const auto& solution : poblacion) {
        fitness_values.push_back(problem->fitness(solution));
    }

    int evaluaciones = static_cast<int>(poblacion.size());
    int generaciones = 0;  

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
            //aplicamos BL solo al 10% de los mejores cromosomas
            int n_mejores = max(1, (int)(0.1 * descendencia.size()));

            vector<pair<tFitness, int>> fitness_indices(descendencia.size());
            for (int i = 0; i < (int)descendencia.size(); ++i) {
                fitness_indices[i] = {fitness_descendencia[i], i};
            }
            
             // Obtener solo los mejores n_mejores usando partial_sort
            partial_sort(fitness_indices.begin(), fitness_indices.begin() + n_mejores, fitness_indices.end(),
            [](const auto &a, const auto &b) {
                return a.first > b.first; // mayor fitness primero
            });

            //int n_mejores = max(1, (int)(0.1 * descendencia.size()));

            for (int k = 0; k < n_mejores; ++k) {

                if (evaluaciones >= maxevals) break;
                int bl_maxevals = maxevals - evaluaciones;
                if (bl_maxevals <= 0) break;

                int idx = fitness_indices[k].second;
                tSolution sol_mejorada = descendencia[idx];
             
                //aplicamos BL
                LocalSearch ls = LocalSearch();
                MHTrayectory *mh = &ls;
                ResultMH result = mh->optimize(problem, sol_mejorada, fitness_descendencia[idx], bl_maxevals);
                
                //actualizamos la solucion y el fitness
                tFitness new_fit = result.fitness;
                evaluaciones += result.evaluations;
                sol_mejorada = result.solution;

                fitness_descendencia[idx] = new_fit;
                descendencia[idx] = sol_mejorada;
                if (evaluaciones >= maxevals) break;
            }
        }

        auto new_best_it = max_element(fitness_descendencia.begin(), fitness_descendencia.end());
        int new_best_idx = distance(fitness_descendencia.begin(), new_best_it);

        //si el mejor de la descendencia es peor que el mejor de la poblacion
        if (fitness_descendencia[new_best_idx] < best_fitness) {
            //sustituimos el peor de la descendencia por el mejor de la poblacion
            auto worst_it = min_element(fitness_descendencia.begin(), fitness_descendencia.end());
            int worst_idx = distance(fitness_descendencia.begin(), worst_it);
            descendencia[worst_idx] = best_solution;
            fitness_descendencia[worst_idx] = best_fitness;
        }
        //actualizamos la poblacion
        poblacion = descendencia;
        fitness_values = fitness_descendencia;
    }

    return ResultMH(best_solution, best_fitness, evaluaciones);
}
