#pragma once

#include <unordered_set>
#include <iomanip>
#include <utility>
#include <string>
#include "mhtrayectory.h"

using namespace std;


class AGEConOrden : public MHTrayectory  {
protected:
    int tam_poblacion = 30; // Tamaño de la población
    double prob_cruce = 1.0; // Tasa de cruce
    double prob_mutacion = 0.1; // Tasa de mutación
    int evaluaciones = 0; // Contador de evaluaciones
public:
    AGEConOrden() : MHTrayectory() {}
    virtual ~AGEConOrden() {}
    virtual ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) override;
};

