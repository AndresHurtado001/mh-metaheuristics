// AGGConOrden.cpp
#include <random.hpp>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_set>
#include <cmath>
#include <unordered_map>

#include "snimpproblem.h"
#include "heuristicproblem.h"
#include "agg-conorden.h"

#include "funciones.h"

using namespace std;


// Evolución generacional con elitismo
ResultMH AGGConOrden::optimize(Problem *problem, const tSolution &current, 
    tFitness fitness, int maxevals) {
    // Inicializar población
    vector<tSolution> poblacion = inicializarPoblacion(problem,tam_poblacion);
    
    // Evaluar población inicial
    vector<tFitness> fitness_values;
    for (const auto& solution : poblacion) {
        fitness_values.push_back(problem->fitness(solution));
    }
    
    int evaluaciones = static_cast<int>(poblacion.size());
    
    // Encontrar el mejor individuo de la población inicial
    auto best_it = max_element(fitness_values.begin(), fitness_values.end());
    int best_idx = distance(fitness_values.begin(), best_it);
    tSolution best_solution = poblacion[best_idx];
    tFitness best_fitness = fitness_values[best_idx];
    
    // Número esperado de cruces (optimización)
    int cruces_esperados = static_cast<int>(ceil(prob_cruce * tam_poblacion / 2.0));
    
    // Número esperado de mutaciones (optimización)
    int mutaciones_esperadas = static_cast<int>(ceil(prob_mutacion * tam_poblacion));
    
    // Mientras no se alcance el criterio de parada
    while (evaluaciones < maxevals) {
        // Selección (toda la población)
        vector<tSolution> padres = operadorSeleccion(poblacion, fitness_values, tam_poblacion);
        
        // Cruce (las primeras n parejas con n siendo los cruces_esperados)
        vector<tSolution> descendencia;
        for (int i = 0; i < tam_poblacion; i += 2) {
            if (i / 2 < cruces_esperados && i + 1 < tam_poblacion) {
                // Aplicar cruce según el tipo seleccionado
                pair<tSolution, tSolution> hijos;
              
                hijos = operadorCruceOrden(padres[i], padres[i + 1], problem);
                
                descendencia.push_back(hijos.first);
                descendencia.push_back(hijos.second);
            } else {
                // No aplicar cruce, copiar los padres
                descendencia.push_back(padres[i]);
                if (i + 1 < tam_poblacion) {
                    descendencia.push_back(padres[i + 1]);
                }
            }
        }
        
        // Mutación (expected_mutations individuos aleatorios)
        for (int i = 0; i < mutaciones_esperadas; i++) {
            int idx = Random::get<int>(0, tam_poblacion - 1);
            operadorMutacion(descendencia[idx], problem);
        }
        
        // Evaluar descendencia
        vector<tFitness> fitness_descendencia;
        for (const auto& solution : descendencia) {
            tFitness fit = problem->fitness(solution);
            fitness_descendencia.push_back(fit);
            evaluaciones++;
            
            // Actualizar la mejor solución encontrada
            if (fit > best_fitness) {
                best_solution = solution;
                best_fitness = fit;
            }
            
            if (evaluaciones >= maxevals) break;
        }
        
        // Elitismo: conservar el mejor individuo si no sobrevivió
        auto new_best_it = max_element(fitness_descendencia.begin(), fitness_descendencia.end());
        int new_best_idx = distance(fitness_descendencia.begin(), new_best_it);
        
        if (fitness_descendencia[new_best_idx] < best_fitness) {
            // Encontrar el peor individuo de la descendencia
            auto worst_it = min_element(fitness_descendencia.begin(), fitness_descendencia.end());
            int worst_idx = distance(fitness_descendencia.begin(), worst_it);
            
            // Reemplazarlo por el mejor de la generación anterior
            descendencia[worst_idx] = best_solution;
            fitness_descendencia[worst_idx] = best_fitness;
        }
        
        // Reemplazamiento: la descendencia se convierte en la nueva población
        poblacion = move(descendencia);
        fitness_values = move(fitness_descendencia);
    }
    
    return {best_solution, best_fitness, evaluaciones};
}
