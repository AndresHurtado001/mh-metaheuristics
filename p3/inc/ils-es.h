#pragma once

#include "mhtrayectory.h"
#include "problem.h"
#include <vector>

class ILS_ES : public MHTrayectory {
public:
    ILS_ES() : MHTrayectory() {}
    virtual ~ILS_ES() {}
    virtual ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals);
};
