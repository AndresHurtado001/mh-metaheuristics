// AGESinOrden.cpp
#include <random.hpp>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_set>
#include <unordered_map>
#include "heuristicproblem.h"
#include "age-sinorden.h"
#include "funciones.h"

using namespace std;

ResultMH AGESinOrden::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
    vector<tSolution> poblacion = inicializarPoblacion(problem, tam_poblacion);
    vector<tFitness> fitness_values;
    
    for (const auto& solution : poblacion)
        fitness_values.push_back(problem->fitness(solution));
    
    int evaluaciones = static_cast<int>(poblacion.size());
    
    auto best_it = max_element(fitness_values.begin(), fitness_values.end());
    int best_idx = distance(fitness_values.begin(), best_it);
    tSolution best_solution = poblacion[best_idx];
    tFitness best_fitness = fitness_values[best_idx];

    while (evaluaciones < maxevals) {
        // Selección de dos padres
        vector<tSolution> padres = operadorSeleccion(poblacion, fitness_values, 2);
        
        // Cruce
        pair<tSolution, tSolution> hijos = operadorCruceReparacion(padres[0], padres[1], problem);

        // Mutación con probabilidad
        if (Random::get<double>(0.0, 1.0) < prob_mutacion)
            operadorMutacion(hijos.first, problem);
        if (Random::get<double>(0.0, 1.0) < prob_mutacion)
            operadorMutacion(hijos.second, problem);

        // Evaluar hijos
        tFitness fit1 = problem->fitness(hijos.first);
        tFitness fit2 = problem->fitness(hijos.second);
        evaluaciones += 2;

        // Elegir el mejor hijo
        tSolution mejor_hijo = fit1 > fit2 ? hijos.first : hijos.second;
        tFitness mejor_fitness = max(fit1, fit2);

        // Reemplazar al peor si mejora
        auto worst_it = min_element(fitness_values.begin(), fitness_values.end());
        int worst_idx = distance(fitness_values.begin(), worst_it);

        if (mejor_fitness > fitness_values[worst_idx]) {
            poblacion[worst_idx] = mejor_hijo;
            fitness_values[worst_idx] = mejor_fitness;
        }

        // Actualizar mejor global
        if (mejor_fitness > best_fitness) {
            best_solution = mejor_hijo;
            best_fitness = mejor_fitness;
        }
    }

    return {best_solution, best_fitness, evaluaciones};
}

