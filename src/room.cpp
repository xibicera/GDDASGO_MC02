#include "room.h"

Room::Room()
{
    randomizedType();
}

RoomType Room::randomizedType()
{   
    // Generating random number within a range of 1-100
    std::random_device rd;
    static std::mt19937 random(rd());
    std::uniform_int_distribution<int> distrib(1, 100);

    int randomVal = distrib(random);

    if (randomVal <= 40)
        roomType = RoomType::ENEMY;
    else if (randomVal <= 65)
        roomType = RoomType::MYSTERY;
    else if (randomVal <= 80)
        roomType = RoomType::TREASURE;
    else if (randomVal <= 95)
        roomType = RoomType::REST;
    else
        roomType = RoomType::MERCHANT;    

    return roomType;
}

void Room::forceType(RoomType type)
{   roomType = type;    }

std::string Room::readTypeName() const
{   return RoomTypeToString.at(roomType);  }

int Room::getX() const
{   return x;   }

int Room::getY() const
{   return y;   }