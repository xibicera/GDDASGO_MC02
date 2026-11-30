#include "search.h"

Routing bfs(const Matrix& m, const std::string& type, bool want)
{
    Routing output;
    bool first = true;
    std::queue<std::vector<int>> queue;

    for (int i = 0; i < COL; i++)
    {
        if(m.isUsed(Matrix::id(0, i)))
        {
            queue.push(std::vector<int>{Matrix::id(0, i)});
        }
    }

    while(!queue.empty())
    {
        std::vector<int> path = queue.front();
        queue.pop();
        int last = path.back();

        if (last / COL == ROW - 1)
        {
            output.checked += 1;
            int count = 0;
            for(size_t i = 0; i < path.size(); i++)
            {
                if(m.whatRoom(i).readTypeName() == type)
                    count++;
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
            
            if(first || better)
            {
                output.path = path;
                output.count = count;
                first = false;
            }
        }
    }
    return output;
}