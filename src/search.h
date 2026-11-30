#pragma once
#include "pch.h"
#include "matrix.h"

struct Routing
{
    std::vector<int> path;
    int count = 0;
    int checked = 0;
};

Routing bfs(const Matrix& m, const std::string& type, bool want);
Routing dfs(const Matrix& m, const std::string& type, bool want);
void dfsCheck(const Matrix& m, int node, std::vector<int>& path, const std::string& type, bool want, Routing& output, int count);