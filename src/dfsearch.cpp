#include "search.h"

//recursive implimentation for dfs
void dfsVisit(const Matrix& m, int node, std::vector<int>& path, const std::string& type, bool want, Routing& output, int count)
{
	path.push_back(node);
	
    if (node / COL == ROW - 1)
    {
        output.checked += 1;
        int count = 0;
        for(size_t i = 0; i < path.size(); i++)
        {
            if(m.whatRoom(path[i]).readTypeName() == type)
            {
                count++;
            }
        }
        bool better = false;
        if (want)
        {
            if(count > output.count)
                better = true;
        }
        else
            if(count < output.count)
                better = true;
        
        if(output.path.empty() || better)
        {
            output.path = path;
            output.count = count;
        }
    }
    else
    {
        std::vector<int> n = m.nextRoom(node);
        for (size_t i = 0; i < n.size(); i++)
        {
            dfsVisit(m, n[i], path, type, want, output, 0);
        }
    }

    path.pop_back();
}

Routing dfs(const Matrix& m, const  std::string& type, bool want)
{
    const auto startTime = std::chrono::steady_clock::now();
    Routing output;
    std::vector<int> path;

    for (int i = 0; i < COL; i++)
    {
        if(m.isUsed(Matrix::id(0, i)))
            dfsVisit(m, Matrix::id(0, i), path, type, want, output, 0);
    }

    const auto elapsed =
        std::chrono::steady_clock::now() - startTime;
    std::cout << "DFS runtime for " << (want ? "most " : "least ")
              << type << ": "
              << std::chrono::duration<double, std::milli>(elapsed).count()
              << " ms\n";
    
    return output;
}