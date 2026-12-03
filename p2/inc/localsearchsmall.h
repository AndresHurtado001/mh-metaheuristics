#pragma once
#include "../common/mhtrayectory.h" // Ensure this file contains the complete definition of MHTrayectory
//#include "mh.h"
#include <random.hpp>
#include <utility>

class LocalSearchSmall : public MHTrayectory {
public:
    LocalSearchSmall() : MHTrayectory() {}
    virtual ~LocalSearchSmall() {}
    ResultMH optimize(Problem *problem,
                                       const tSolution &current,
                                       tFitness fitness,
                                       int maxevals) override;
};
