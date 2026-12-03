#pragma once
#include <heuristicmh.h>
#include <algorithm>

class GreedySearch : public HeuristicMH {
    public:
      GreedySearch() : HeuristicMH() {}
      virtual ~GreedySearch() {}
      ResultMH optimize(HeuristicProblem *problem, int maxevals) override;

};
