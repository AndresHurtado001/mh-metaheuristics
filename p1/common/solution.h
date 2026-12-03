#pragma once
#include <vector>

/**
 * Represent a new option to create the solution.
 */
typedef int tOption;

/**
 * Typedef for the fitness function return type.
 *
 * This is an example, change it for your specific problem.
 *
 */
typedef float tFitness;

/**
 * Represent the new option to select the heuristic
 */
typedef tFitness tHeuristic;

/**
 * Represent the domain of the solution
 */
typedef int tDomain;

/**
 * Solution class to represent a solution to the given problem.
 *
 * This is an example, change it for your specific problem.
 */
typedef std::vector<tDomain> tSolution;