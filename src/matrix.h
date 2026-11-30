#pragma once
#include "pch.h"
#include "room.h"

constexpr int COL = 8;
constexpr int ROW = 12;
constexpr int NODES = COL * ROW; // 96 nodes

class Matrix
{
private:
    std::vector<std::vector<bool>> adjacency;
    std::vector<bool> used;

    bool cross(int f, int iCol, int toCol) const;

public:
    std::vector<Room> rooms; //made public to be accessible by other functions
    
    Matrix();
    static int id(int f, int col) { return f * COL + col; }
    const Room& whatRoom(int roomNode) const;
    void generateMap(int paths = 6);
    void nodeConnect(int x, int y);
    bool connected(int x, int y) const;
    bool isUsed(int node) const;
    std::vector<int> nextRoom(int from) const;

};