#pragma once
#include <mh.h>
#include <heuristicmh.h>

using namespace std;

class RandomSearch : public HeuristicMH {
    public:
      RandomSearch() : HeuristicMH() {}
      virtual ~RandomSearch() {}
      ResultMH optimize(HeuristicProblem *problem, int maxevals) override;
    };