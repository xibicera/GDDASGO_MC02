#pragma once
#include "pch.h"
#include "matrix.h"

std::vector<int> bfs(const Matrix& m);
std::vector<int> bfs(const Matrix& m, int start);

std::vector<int> dfs(const Matrix& m);
std::vector<int> dfs(const Matrix& m, int start);
