#include "djk.h"

#include <limits>
#include <queue>

namespace
{
bool isRestOrMerchant(const std::string& type)
{
    return type == "rest" || type == "merchant";
}
}

int dijkstraEdgeWeight(const Matrix& m, int from, int to)
{
    const std::string fromType = m.whatRoom(from).readTypeName();
    const std::string toType = m.whatRoom(to).readTypeName();
    int weight = 1;

    if (fromType == "enemy" || toType == "enemy")
    {
        weight = 1;
    }
    else if ((fromType == "treasure" && toType == "mystery") ||
             (fromType == "mystery" && toType == "treasure"))
    {
        weight = 1;
    }
    else if ((fromType == "treasure" && isRestOrMerchant(toType)) ||
             (isRestOrMerchant(fromType) &&
              (toType == "treasure" || toType == "mystery")))
    {
        weight = 2;
    }
    else if (fromType == "mystery" && isRestOrMerchant(toType))
    {
        weight = 3;
    }
    else if (isRestOrMerchant(fromType) && isRestOrMerchant(toType))
    {
        weight = 4;
    }

    if (std::abs(from % COL - to % COL) == 2)
    {
        ++weight;
    }

    return weight;
}

DijkstraRouting dijkstra(const Matrix& m)
{
    DijkstraRouting result;
    const int infinity = std::numeric_limits<int>::max();
    std::vector<int> distances(NODES, infinity);
    std::vector<int> previous(NODES, -1);
    using QueueEntry = std::pair<int, int>;
    std::priority_queue<QueueEntry, std::vector<QueueEntry>,
                        std::greater<QueueEntry>> pending;

    for (int col = 0; col < COL; ++col)
    {
        const int start = Matrix::id(0, col);
        if (m.isUsed(start))
        {
            distances[start] = 0;
            pending.push({0, start});
        }
    }

    for (int node = 0; node < NODES; ++node)
    {
        for (int next : m.nextRoom(node))
        {
            result.mapCostTotal += dijkstraEdgeWeight(m, node, next);
        }
    }

    while (!pending.empty())
    {
        const auto [cost, node] = pending.top();
        pending.pop();
        if (cost != distances[node])
        {
            continue;
        }

        ++result.checked;
        if (node / COL == ROW - 1)
        {
            result.cost = cost;
            for (int current = node; current != -1; current = previous[current])
            {
                result.path.push_back(current);
            }
            std::reverse(result.path.begin(), result.path.end());
            return result;
        }

        for (int next : m.nextRoom(node))
        {
            const int nextCost = cost + dijkstraEdgeWeight(m, node, next);
            if (nextCost < distances[next])
            {
                distances[next] = nextCost;
                previous[next] = node;
                pending.push({nextCost, next});
            }
        }
    }

    return result;
}