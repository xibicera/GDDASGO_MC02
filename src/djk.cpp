#include "djk.h"

#include <cstdlib>
#include <limits>
#include <queue>
#include <stdexcept>

namespace
{
struct DijkstraMap
{
    std::vector<std::string> roomTypes = std::vector<std::string>(NODES);
    std::vector<std::vector<int>> edges = std::vector<std::vector<int>>(NODES);

    void setRoom(int row, int col, const std::string& type)
    {
        roomTypes[Matrix::id(row, col)] = type;
    }

    void connect(int fromRow, int fromCol, int toRow, int toCol)
    {
        edges[Matrix::id(fromRow, fromCol)].push_back(Matrix::id(toRow, toCol));
    }
};

bool isRestOrMerchant(const std::string& type)
{
    return type == "rest" || type == "merchant";
}

int edgeWeight(const std::string& fromType, const std::string& toType,
               int from, int to)
{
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

DijkstraMap createDijkstraMap()
{
    DijkstraMap map;
    for (int col = 2; col <= 4; ++col)
    {
        map.setRoom(0, col, "enemy");
        map.connect(0, col, 1, 3);
        map.setRoom(ROW - 1, col, "rest");
        map.connect(10, 3, ROW - 1, col);
    }

    const std::vector<std::string> spineTypes = {
        "treasure", "rest", "mystery", "treasure", "mystery",
        "treasure", "mystery", "treasure", "rest", "enemy"
    };
    for (size_t i = 0; i < spineTypes.size(); ++i)
    {
        const int row = static_cast<int>(i) + 1;
        map.setRoom(row, 3, spineTypes[i]);
        if (row > 1)
        {
            map.connect(row - 1, 3, row, 3);
        }
    }

    return map;
}
}

int dijkstraEdgeWeight(const Matrix& m, int from, int to)
{
    return edgeWeight(m.whatRoom(from).readTypeName(),
                      m.whatRoom(to).readTypeName(), from, to);
}

DijkstraRouting dijkstra(const Matrix&)
{
    const DijkstraMap map = createDijkstraMap();
    DijkstraRouting result;
    const int infinity = std::numeric_limits<int>::max();
    std::vector<int> distances(NODES, infinity);
    std::vector<int> previous(NODES, -1);
    using QueueEntry = std::pair<int, int>;
    std::priority_queue<QueueEntry, std::vector<QueueEntry>,
                        std::greater<QueueEntry>> pending;

    for (int col = 2; col <= 4; ++col)
    {
        const int start = Matrix::id(0, col);
        distances[start] = 0;
        pending.push({0, start});
    }

    for (int node = 0; node < NODES; ++node)
    {
        for (int next : map.edges[node])
        {
            result.mapCostTotal += edgeWeight(
                map.roomTypes[node], map.roomTypes[next], node, next);
        }
    }
    if (result.mapCostTotal != 18)
    {
        throw std::logic_error("The Dijkstra-only map must have total cost 18.");
    }

    const auto startTime = std::chrono::steady_clock::now();
    int destination = -1;
    while (!pending.empty())
    {
        const QueueEntry entry = pending.top();
        const int cost = entry.first;
        const int node = entry.second;
        pending.pop();
        if (cost != distances[node])
        {
            continue;
        }

        ++result.checked;
        if (node / COL == ROW - 1)
        {
            destination = node;
            result.cost = cost;
            break;
        }

        for (int next : map.edges[node])
        {
            const int nextCost = cost + edgeWeight(
                map.roomTypes[node], map.roomTypes[next], node, next);
            if (nextCost < distances[next])
            {
                distances[next] = nextCost;
                previous[next] = node;
                pending.push({nextCost, next});
            }
        }
    }

    const auto elapsed =
        std::chrono::steady_clock::now() - startTime;
    std::cout << "Dijkstra runtime: "
              << std::chrono::duration<double, std::milli>(elapsed).count()
              << " ms\n";
    std::cout << "Dijkstra-only map edge-weight total: "
              << result.mapCostTotal << "\n";
    std::cout << "Dijkstra uses a separate fixed map, not the BFS/DFS map.\n";

    if (destination != -1)
    {
        for (int current = destination; current != -1;
             current = previous[current])
        {
            result.path.push_back(current);
        }
        std::reverse(result.path.begin(), result.path.end());
    }

    return result;
}
