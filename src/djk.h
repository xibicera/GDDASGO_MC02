#pragma once

#include "matrix.h"

struct DijkstraRouting
{
    std::vector<int> path;
    int cost = -1;
    int checked = 0;
    int mapCostTotal = 0;
};

int dijkstraEdgeWeight(const Matrix& m, int from, int to);
DijkstraRouting dijkstra(const Matrix& m);