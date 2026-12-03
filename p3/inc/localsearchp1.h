#pragma once

#include "mhtrayectory.h"

#include <vector>

class LocalSearchP1 : public MHTrayectory {
public:
    LocalSearchP1() : MHTrayectory() {}
    virtual ~LocalSearchP1() {}
    ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) override;
};

