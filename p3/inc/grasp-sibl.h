#pragma once
#include "mhtrayectory.h"
#include "problem.h"
#include <vector>

class GRASP_SIBL : public MHTrayectory {
public:
    GRASP_SIBL() : MHTrayectory() {}
    virtual ~GRASP_SIBL() {}
    virtual ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals);
};
