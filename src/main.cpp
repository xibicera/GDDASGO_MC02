#include <cassert>
#include "pch.h"
#include "room.h"
#include "matrix.h"
#include "search.h"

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

void printBFSRoute(const Matrix& m, const Routing& r, std::string type)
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
    std::cout << "\n\n";
}

void printDFSRoute(const Matrix& m, const Routing& r, std::string type)
{
    std::cout << "times entered: " << r.count << " routes checked in total: " << r.checked << "\n";
    std::cout << "Most " << type << ": ";
    for (size_t i = 0; i < r.path.size(); i++)
    {
        const Room& room = m.whatRoom(r.path[i]);
        std::cout << "(" << room.getX() + 1 << " , " << room.getY() << ")";
        if(i < r.path.size() - 1)
        {
            std::cout << " -> ";
        }
    }
    std::cout << "\n\n";
}

int main()
{

    Matrix m;
    m.generateMap(6);
    printAdjacencyMatrix(m);
    printMatrix(m);
    printBFSRoute(m ,bfs(m, "treasure", true), "treasure");
    printBFSRoute(m ,bfs(m, "mystery", true), "mystery");
    printBFSRoute(m ,bfs(m, "enemy", false), "enemy");
    printBFSRoute(m ,bfs(m, "enemy", true), "enemy");
    printDFSRoute(m ,bfs(m, "treasure", true), "treasure");
    printDFSRoute(m ,bfs(m, "mystery", true), "mystery");
    printDFSRoute(m ,bfs(m, "enemy", false), "enemy");
    printDFSRoute(m ,bfs(m, "enemy", true), "enemy");

    for (int i = 0; i < 10000; i++)
    {
        Matrix t;
        t.generateMap(6);
        validate(t);
    }
    std::cout << "\nAll 10000 maps passed.\n";
}