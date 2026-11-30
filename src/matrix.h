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

    //returns a floor, column into one node number
    static int id(int f, int col) { return f * COL + col; }

    //explains the type of room
    const Room& whatRoom(int roomNode) const;

    //generates entire map matrix
    void generateMap(int paths = 6);

    //connect node to another
    void nodeConnect(int x, int y);

    //checks if nodes are connected
    bool connected(int x, int y) const;

    //checks if room is vacant; returns 1
    bool isUsed(int node) const;
    std::vector<int> nextRoom(int from) const;

};