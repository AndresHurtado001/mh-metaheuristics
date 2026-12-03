#pragma once
#include "mhtrayectory.h"
#include "problem.h"
#include <vector>

class GRASP_NOBL : public MHTrayectory {
public:
    GRASP_NOBL() : MHTrayectory() {}
    virtual ~GRASP_NOBL() {}
    virtual ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals);
};
