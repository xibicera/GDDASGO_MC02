#include <cassert>
#include "pch.h"
#include "room.h"
#include "matrix.h"
#include "search.h"
#include "djk.h"

void printAdjacencyMatrix(const Matrix& m)
{
    for (int c = 0; c < NODES; c++)
    {   
        for (int i = 0; i < NODES; i++)
        {
            std::cout << (m.connected(c, i));
        }  
        std::cout << '\n';
    }
    std::cout << '\n' << std::endl;
}

void printAdjacencyList(const Matrix& m)
{
    std::cout << "Adjacency List (node id (column, floor) -> neighbors):\n";
    for (int node = 0; node < NODES; ++node)
    {
        if (!m.isUsed(node))
        {
            continue;
        }

        const Room& room = m.whatRoom(node);
        std::cout << node << " (" << room.getX() + 1 << ", "
                  << room.getY() << ") -> ";
        const std::vector<int> neighbors = m.nextRoom(node);
        if (neighbors.empty())
        {
            std::cout << "{}";
        }
        else
        {
            std::cout << "{";
            for (size_t i = 0; i < neighbors.size(); ++i)
            {
                const int neighbor = neighbors[i];
                const Room& neighborRoom = m.whatRoom(neighbor);
                std::cout << neighbor << " (" << neighborRoom.getX() + 1
                          << ", " << neighborRoom.getY() << ")";
                if (i + 1 < neighbors.size())
                {
                    std::cout << ", ";
                }
            }
            std::cout << "}";
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

void printMatrix(const Matrix& m)
{
    // Print top row first. Each node row is preceded by a line of edges.
    for (int r = ROW - 1; r >= 0; r--)
    {
        if (r < ROW - 1)
        {
            // edges between row r and r+1
            std::string line(COL * 2, ' ');
            for (int c = 0; c < COL; c++)
            {
                int from = Matrix::id(r, c);
                if (c > 0 && m.connected(from, Matrix::id(r + 1, c - 1))) line[c * 2 - 1] = '\\';
                if (m.connected(from, Matrix::id(r + 1, c)))               line[c * 2]     = '|';
                if (c < COL - 1 && m.connected(from, Matrix::id(r + 1, c + 1))) line[c * 2 + 1] = '/';
            }
            std::cout << "   " << line << '\n';
        }

        //floor numbers
        std::cout << (r + 1 < 10 ? " " : "") << r + 1 << " ";
        for (int c = 0; c < COL; c++)
        {   
            //symbols for room readibilitty
            if (m.isUsed(Matrix::id(r, c)))
            {
                std::string typeName = m.whatRoom(Matrix::id(r, c)).readTypeName();
                if (typeName == "enemy")
                    std::cout << 'E';
                else if (typeName == "treasure")
                    std::cout << 'T';
                else if (typeName == "rest")
                    std::cout << 'R';
                else if (typeName == "mystery")
                    std::cout << '?';
                else if (typeName == "merchant")
                    std::cout << 'S';
            }
            else
                std::cout << '.';

            std::cout << ' ';
        }
        std::cout << '\n';
    }
}

void validate(const Matrix& m)
{
    for (int r = 0; r < ROW; r++)
    {
        for (int c = 0; c < COL; c++)
        {
            int node = Matrix::id(r, c);

            int out = 0, in = 0;
            for (int other = 0; other < NODES; other++)
            {
                if (m.connected(node, other))
                {
                    out++;
                    // edge must go exactly one row up and at most one column sideways
                    assert(other / COL == r + 1);
                    assert(std::abs(other % COL - c) <= 1);
                }
                if (m.connected(other, node)) in++;
            }

            if (m.isUsed(node))
            {
                if (r < ROW - 1) assert(out > 0);  
                if (r > 0)               assert(in  > 0);  
            }
            else
            {
                assert(out == 0 && in == 0);               
            }

            // no crossing edges
            if (r < ROW - 1 && c < COL - 1)
            {
                bool diagRight = m.connected(node, Matrix::id(r + 1, c + 1));
                bool diagLeft  = m.connected(Matrix::id(r, c + 1), Matrix::id(r + 1, c));
                assert(!(diagRight && diagLeft));
            }
        }
    }
}

template <typename Search>
auto runTimed(Search search, double& elapsedMilliseconds)
{
    const auto start = std::chrono::steady_clock::now();
    auto result = search();
    const auto end = std::chrono::steady_clock::now();
    elapsedMilliseconds =
        std::chrono::duration<double, std::milli>(end - start).count();
    return result;
}

void printBFSRoute(const Matrix& m, const Routing& r, std::string type,
                   double elapsedMilliseconds)
{
    std::cout << "times entered: " << r.count << " routes checked in total: " << r.checked << "\n";
    std::cout << "Most " << type << ": ";
    for (size_t i = 0; i < r.path.size(); i++)
    {
        const Room& room = m.whatRoom(r.path[i]);
        std::cout << "(" << room.getX() + 1 << ", " << room.getY() << ")";
        if(i < r.path.size() - 1)
        {
            std::cout << " -> ";
        }
    }
    std::cout << "\nRuntime: " << elapsedMilliseconds << " ms\n\n";
}

void printDFSRoute(const Matrix& m, const Routing& r, std::string type,
                   double elapsedMilliseconds)
{
    std::cout << "times entered: " << r.count << " routes checked in total: " << r.checked << "\n";
    std::cout << "Most " << type << ": ";
    for (size_t i = 0; i < r.path.size(); i++)
    {
        const Room& room = m.whatRoom(r.path[i]);
        std::cout << "(" << room.getX() + 1 << ", " << room.getY() << ")";
        if(i < r.path.size() - 1)
        {
            std::cout << " -> ";
        }
    }
    std::cout << "\nRuntime: " << elapsedMilliseconds << " ms\n\n";
}

void printDijkstraRoute(const Matrix& m, const DijkstraRouting& r)
{
    std::cout << "Dijkstra lowest-cost route: ";
    if (r.path.empty())
    {
        std::cout << "No route found.\n";
    }
    else
    {
        for (size_t i = 0; i < r.path.size(); ++i)
        {
            const Room& room = m.whatRoom(r.path[i]);
            std::cout << "(" << room.getX() + 1 << ", " << room.getY() << ")";
            if (i + 1 < r.path.size())
            {
                std::cout << " -> ";
            }
        }
        std::cout << "\nRoute cost: " << r.cost << '\n';
    }

    std::cout << "Total weight of all map edges: " << r.mapCostTotal
              << " (reference value: 18)\n"
              << "Nodes checked: " << r.checked << "\n\n";
}

int main()
{

    Matrix m;
    m.generateMap(6);
    printAdjacencyMatrix(m);
    printAdjacencyList(m);
    printMatrix(m);
    double bfsTreasureMs;
    const Routing bfsTreasure = runTimed(
        [&] { return bfs(m, "treasure", true); }, bfsTreasureMs);
    printBFSRoute(m, bfsTreasure, "treasure", bfsTreasureMs);
    double bfsMysteryMs;
    const Routing bfsMystery = runTimed(
        [&] { return bfs(m, "mystery", true); }, bfsMysteryMs);
    printBFSRoute(m, bfsMystery, "mystery", bfsMysteryMs);
    double bfsSafestMs;
    const Routing bfsSafest = runTimed(
        [&] { return bfs(m, "enemy", false); }, bfsSafestMs);
    printBFSRoute(m, bfsSafest, "enemy", bfsSafestMs);
    double bfsDangerousMs;
    const Routing bfsDangerous = runTimed(
        [&] { return bfs(m, "enemy", true); }, bfsDangerousMs);
    printBFSRoute(m, bfsDangerous, "enemy", bfsDangerousMs);

    double dfsTreasureMs;
    const Routing dfsTreasure = runTimed(
        [&] { return dfs(m, "treasure", true); }, dfsTreasureMs);
    printDFSRoute(m, dfsTreasure, "treasure", dfsTreasureMs);
    double dfsMysteryMs;
    const Routing dfsMystery = runTimed(
        [&] { return dfs(m, "mystery", true); }, dfsMysteryMs);
    printDFSRoute(m, dfsMystery, "mystery", dfsMysteryMs);
    double dfsSafestMs;
    const Routing dfsSafest = runTimed(
        [&] { return dfs(m, "enemy", false); }, dfsSafestMs);
    printDFSRoute(m, dfsSafest, "enemy", dfsSafestMs);
    double dfsDangerousMs;
    const Routing dfsDangerous = runTimed(
        [&] { return dfs(m, "enemy", true); }, dfsDangerousMs);
    printDFSRoute(m, dfsDangerous, "enemy", dfsDangerousMs);
    printDijkstraRoute(m, dijkstra(m));

    for (int i = 0; i < 10000; i++)
    {
        Matrix t;
        t.generateMap(6);
        validate(t);
    }
    std::cout << "\nAll 10000 maps passed.\n";
}