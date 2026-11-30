#pragma once
#include "pch.h"

enum class RoomType{ ENEMY, TREASURE, MERCHANT, REST, MYSTERY };

extern const std::map<RoomType, std::string> RoomTypeToString;

class Room
{
private:
    RoomType roomType;
    int x;
    int y;

public:
    Room();
    Room(int x, int y);
    RoomType randomizedType();
    std::string readTypeName() const;
    void forceType(RoomType type);

    int getX() const;
    int getY() const;
};
