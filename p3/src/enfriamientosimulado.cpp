#include "enfriamientosimulado.h"
#include <algorithm>
#include <random>
#include <iostream>
#include <vector>
#include "heuristicproblem.h"
#include <chrono>
#include <iomanip>
#include <cmath>

using namespace std;

ResultMH EnfriamientoSimulado::optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) {
  
    // Parámetros del algoritmo según especificaciones EXACTAS
    int size = current.size();
    int max_vecinos = 5 * size; // máx_vecinos = 5·m (tamaño de la solución)
    int max_exitos = max(1, (int)(0.1 * max_vecinos)); // máx_éxitos = 0,1 · máx_vecinos
    
    // El número de iteraciones (enfriamientos) M = maxevals/máx_vecinos
    // Para ES standalone: maxevals = 1000, para ILS-ES: maxevals = 100
    int M = maxevals / max_vecinos;
    if (M == 0) M = 1; // Protección para casos donde max_vecinos > maxevals
    
    // Cálculo de la temperatura inicial según la fórmula:
    // T0 = (µ · Coste(S0)) / (-ln(φ))
    // donde φ = 0,3 y µ = 0,2
    double coste_s0 = fitness; // Coste de la solución inicial
    double t0 = (mu * coste_s0) / (-log(phi));
    
    // Verificar que T0 > Tf (¡comprobando siempre que sea menor que la inicial!)
    // La temperatura final Tf se fijará a 10^-3
    // (La especificación no dice qué hacer si falla, solo verificar)
    
    // Esquema de enfriamiento de Cauchy modificado:
    // β = (T0 - Tf) / (M · T0 · Tf)
    double beta = (t0 - tf) / (M * t0 * tf);
    double T = t0;

    tSolution current_solution = current; 
    tSolution best_solution = current;
    tFitness best_fitness = fitness;
    tFitness current_fitness = fitness;

    int evaluations = 1;  // Contador total de evaluaciones

    mt19937 rng(random_device{}());
    uniform_real_distribution<double> dist01(0.0, 1.0);
    
    for (int iter = 0; evaluations < maxevals && T > tf; ++iter) {
        
        // Condición de enfriamiento L(T): inicializar contadores
        int exitos = 0;
        int vecinos_generados = 0;
        
        // Para asegurarse de poder generar todo el entorno, 
        // a la hora de escoger el objeto a quitar se seleccionará un movimiento distinto sin repetición
        vector<int> posiciones(size);
        iota(posiciones.begin(), posiciones.end(), 0);
        shuffle(posiciones.begin(), posiciones.end(), rng);
        int pos_idx = 0;

        
        // Condición de enfriamiento L(T): Se enfriará la temperatura cuando:
        // - se haya generado un número máximo de vecinos máx_vecinos (independientemente de si han sido o no aceptados)
        // - o bien cuando se haya aceptado un número máximo de los vecinos generados máx_éxitos
        while (vecinos_generados < max_vecinos && exitos < max_exitos && evaluations < maxevals) {
            
            // Operador de Vecino y exploración del entorno para L(T):
            // En cada paso de la exploración se elegirá un movimiento (posición a cambiar y nuevo valor) 
            // elegido de forma aleatoria
            if (pos_idx >= size) {
                shuffle(posiciones.begin(), posiciones.end(), rng);
                pos_idx = 0;
            }
            int idx = posiciones[pos_idx++];

            // Generar listas de seleccionados y no seleccionados
            vector<int> selected = current_solution;
            vector<bool> is_selected(problem->getSolutionDomainRange().second, false);
            
            for (int v : selected) is_selected[v] = true;

            vector<int> not_selected;
            for (int i = 0; i < is_selected.size(); ++i)
                if (!is_selected[i]) not_selected.push_back(i);

            if (not_selected.empty()) break;

            // Elegir nuevo valor aleatorio
            int j = rng() % not_selected.size();
            
            //  generar una única solución vecina de forma aleatoria
            tSolution neighbor = current_solution;
            neighbor[idx] = not_selected[j];
            tFitness neighbor_fitness = problem->fitness(neighbor);
            // Incrementar contadores
            evaluations++;
            vecinos_generados++;
            
            // Criterio de aceptación: Δf = f(s) - f(s')
            // Para maximización: si neighbor_fitness > current_fitness entonces Δf < 0 (mejora)
            double delta_f = current_fitness - neighbor_fitness;
            
            // If ((Δf < 0) or (U(0,1) <= exp(-Δf/T))) then
            if (delta_f < 0 || dist01(rng) <= exp(-delta_f / T)) {
                // S ← s'; incrementar éxitos
                current_solution = neighbor;
                current_fitness = neighbor_fitness;
                exitos++;
                
                // If COST(s) is better than COST(Best Solution) then Best Solution ← s;
                if (current_fitness > best_fitness) {
                    best_solution = current_solution;
                    best_fitness = current_fitness;
                }
            
                // Reiniciar ciclo de posiciones tras un éxito
                shuffle(posiciones.begin(), posiciones.end(), rng);
                pos_idx = 0;
            }
        }
        
        // T ← g(T): Esquema de enfriamiento de Cauchy modificado
        // Tk+1 = Tk / (1 + β · Tk)
        T = T / (1 + beta * T);
        
        // Asegurar que T no baje de Tf
        if (T < tf) T = tf;
        
        // Condición de parada: El algoritmo finalizará cuando el número de éxitos 
        // en el enfriamiento actual sea igual a 0
        if (exitos == 0) {
            break;
        }
    } 

    //cout << "ES terminado - Evaluaciones: " << evaluations << "/" << maxevals << endl;

    return ResultMH(best_solution, best_fitness, evaluations);
}