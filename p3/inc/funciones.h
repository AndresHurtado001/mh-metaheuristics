#pragma once

#include "heuristicproblem.h"
#include <random.hpp>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <unordered_set>
#include <cmath>
#include <unordered_map>
#include <utility>
#include <vector>


using namespace std;

vector<tSolution> inicializarPoblacion(Problem *problem, int tam_poblacion);
tSolution construir_solucion_grasp(HeuristicProblem* problem, std::mt19937& rng);
vector<tSolution> operadorSeleccion(const vector<tSolution>& poblacion,const vector<tFitness>& fitness, int num_padres);
void operadorMutacion(tSolution& solution, Problem *problem);
pair<tSolution, tSolution> operadorCruceOrden(const tSolution& padre1, const tSolution& padre2, Problem *problem);
pair<tSolution, tSolution>  operadorCruceReparacion(const tSolution& padre1, const tSolution& padre2, Problem *problem);

