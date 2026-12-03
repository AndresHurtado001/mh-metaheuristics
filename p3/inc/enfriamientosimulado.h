#pragma once

#include "mhtrayectory.h"

#include <vector>

class EnfriamientoSimulado : public MHTrayectory {
protected:
    // Parámetros según especificación:
    // φ = 0,3 (probabilidad de aceptar una solución un µ por 1 peor que la inicial)
    // µ = 0,2 (factor de deterioro)
    // Tf = 10^-3 = 0.001 (temperatura final)
    double mu = 0.2;
    double phi = 0.3;
    double tf = 0.001; // Temperatura final según especificación: Tf = 10^-3

    
public:
    EnfriamientoSimulado() : MHTrayectory() {}
    virtual ~EnfriamientoSimulado() {}
    ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) override;
};
