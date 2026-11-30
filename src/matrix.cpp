#include "matrix.h"

Matrix::Matrix() : adjacency(NODES, std::vector<bool>(NODES, false)), used(NODES, false)
{
    for (int i = 0; i < ROW; i++)
    {
        for (int j = 0; j < COL; j++)
        {
            rooms.push_back(Room(j,i));
        }
    }
}

void Matrix::nodeConnect(int x, int y) { adjacency[x][y] = true;}
bool Matrix::connected(int x, int y) const { return adjacency[x][y]; }
bool Matrix::isUsed(int node) const { return used[node]; }
const Room& Matrix::whatRoom(int roomNode) const { return rooms[roomNode];}

std::vector<int> Matrix::nextRoom(int x) const 
{
    std::vector<int> res;
    for (int i = 0; i < NODES; i++)
    {
        if (adjacency[x][i]) res.push_back(i);
    }
    return res;
}

bool Matrix::cross(int f, int fCol, int toCol) const
{
    if(toCol == fCol + 1)
        return adjacency[id(f, fCol + 1)][id(f + 1, fCol)];
    if(toCol == fCol - 1)
        return adjacency[id(f, fCol - 1)][id(f + 1, fCol)];
    return false;
}

void Matrix::generateMap(int paths)
{
    static std::mt19937 rngsus = [] {
        auto now = std::chrono::high_resolution_clock::now().time_since_epoch().count();
        return std::mt19937(static_cast<unsigned int>(now) ^ std::random_device{}());
    }();

    std::uniform_int_distribution<int> colDist(0, COL - 1);

    int fStart = -1;
    for (int i = 0; i < paths; i++)
    {
        int col = colDist(rngsus);
        if (i == 1)
            while (col == fStart)
                col = colDist(rngsus);
        if (i == 0)
            fStart = col;

        used[id(0, col)] = true;

        for (int j = 0; j < ROW - 1; j++)            
        {
            std::vector<int> directions;
            for (int k = -1; k <= 1; k++)            
            {
                int next = col + k;
                if (next < 0 || next >= COL)
                    continue;
                if (cross(j, col, next))
                    continue;
                directions.push_back(next);
            }

            std::uniform_int_distribution<int> choose(0, (int)directions.size() - 1);
            int nextColumn = directions[choose(rngsus)];

            nodeConnect(id(j, col), id(j + 1, nextColumn));
            used[id(j + 1, nextColumn)] = true;  
            col = nextColumn;
        }

        //force room type to specific rows
        for (int j = 0; j < ROW - 1; j++)            
        {
            if (used[id(0, j)])
                rooms[id(0, j)].forceType(RoomType::ENEMY);
            if (used[id(7, j)])
                rooms[id(7, j)].forceType(RoomType::TREASURE);
            if (used[id(ROW - 1, j)])
                rooms[id(ROW - 1, j)].forceType(RoomType::REST);
        }
    }
}