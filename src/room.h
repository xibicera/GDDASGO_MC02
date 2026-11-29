#pragma once
#include "pch.h"

enum class RoomType{ ENEMY, TREASURE, MERCHANT, REST, MYSTERY };
map<RoomType, string> RoomTypeToString = {
    { RoomType::ENEMY, "enemy" },
    { RoomType::TREASURE, "treasure" },
    { RoomType::MERCHANT, "merchant"},
    { RoomType::REST, "rest"},
    { RoomType::MYSTERY, "mystery"}
};

class Room
{
private:
    RoomType roomType;
    int x;
    int y;

public:
    Room();
    RoomType randomizedType();
    string readTypeName(RoomType type) const;

    int getX() const;
    int getY() const;
};
