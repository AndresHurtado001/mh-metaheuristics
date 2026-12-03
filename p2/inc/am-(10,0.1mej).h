#pragma once

#include <unordered_set>
#include <iomanip>
#include <utility>
#include <string>
#include "mhtrayectory.h"

using namespace std;

class AM1001mej : public MHTrayectory  {
protected:
    int tam_poblacion = 30; // Tamaño de la población
    double prob_cruce = 1.0; // Tasa de cruce
    double prob_mutacion = 0.1; // Tasa de mutación
    int evaluaciones = 0; // Contador de evaluaciones
    double prob_seleccion = 0.1; // Tasa de selección
public:
    AM1001mej() : MHTrayectory() {}
    virtual ~AM1001mej() {}
    ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) override;
};