#pragma once

#include "solution.h"
#include "random.hpp"

// get base random alias which is auto seeded and has static API and internal
// state it is not threads secure, you can also use ::random_thread_local
using Random = effolkronium::random_static;

//class SolutionFactoringInfo {};

/**
 * Problem class to solve the given problem in metaheuristic.
 *
 * @author your_name
 * @version 1.0
 */
class Problem {
public:
    Problem() {}
    virtual tFitness fitness(const tSolution &solution) = 0;
    
    virtual tFitness fitness(const tSolution &solution, unsigned pos_previous, tDomain new_value) {
        tSolution newsol(solution);
        newsol[pos_previous] = new_value;
        return fitness(newsol);
    }
     
    virtual tSolution createSolution() = 0;
    virtual size_t getSolutionSize() = 0;
    virtual std::pair<tDomain, tDomain> getSolutionDomainRange() = 0;
};

