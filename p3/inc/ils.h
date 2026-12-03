#pragma once

#include "mhtrayectory.h"
#include "problem.h"
#include <vector>

class ILS : public MHTrayectory {
public:
    ILS() : MHTrayectory() {}
    virtual ~ILS() {}
    virtual ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals);
};

