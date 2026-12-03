#pragma once
#include <algorithm>
#include <iostream>
#include <string>
#include "../common/heuristicproblem.h"

class SnimpProblem : public HeuristicProblem {
    private:
        int num_nodes;
        int num_edges;
        std::vector<std::vector<int>> adj_list; // Lista de adyacencia para representar el grafo
        std::string filename;
        size_t size; // Número de nodos a seleccionar (tamaño de la solución)

    public:
        SnimpProblem(const std::string& filename, size_t size);
        void load_graph();
        tFitness fitness(const tSolution &solution) override;
        tSolution createSolution() override;
        size_t getSolutionSize() override { return size; }
        std::pair<tDomain, tDomain> getSolutionDomainRange() override {
            return {0, num_nodes -1};
        }
        vector<tHeuristic> heuristic(tSolution &current_sol, const vector<tOption> &options) override;
        virtual ~SnimpProblem() {}
    };
