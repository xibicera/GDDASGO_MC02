#include "search.h"

Routing dfs(const Matrix& m, const std::string& type, bool want)
{
	Routing output;
	int n = NODES;
	std::vector<bool> visited(n, false);

	std::stack<std::vector<int>> st;

	// going thru the 1st row for starting nodes
	for (int i = 0;i < COL;i++) {
		if (m.isUsed(Matrix::id(0, i))) {
			st.push(Matrix::id(0, i));
		}
	}

	// ok now traverse or smth
	while (!st.empty()) {
		int curr = st.top();
		st.pop();

		if (visited[curr]) continue;

		visited[curr] = true;

		for (int i = m[curr].size() - 1;i >= 0;--i) {
			int neighbor = Matrix::id(curr,i);
			if (!visited[neighbor]) {
				st.push(neighbor);
			}
		}
	}

	output.path = st;
	output.count = st.size();
	return output;
}