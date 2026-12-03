#pragma once

#include "mhtrayectory.h"

#include <vector>


class BMB : public MHTrayectory {
public:
    BMB() : MHTrayectory() {}
    virtual ~BMB() {}
    ResultMH optimize(Problem *problem, const tSolution &current, tFitness fitness, int maxevals) override;
};
