#include "room.h"

const std::map<RoomType, std::string> RoomTypeToString = {
    { RoomType::ENEMY,    "enemy"    },
    { RoomType::TREASURE, "treasure" },
    { RoomType::MERCHANT, "merchant" },
    { RoomType::REST,     "rest"     },
    { RoomType::MYSTERY,  "mystery"  }
};

Room::Room() : roomType(RoomType::ENEMY), x(0), y(0)
{
    randomizedType();
}

Room::Room(int x, int y) : roomType(RoomType::ENEMY), x(x), y(y)
{
    randomizedType();
}

RoomType Room::randomizedType()
{
    static std::mt19937 randomized = [] {
        const auto now = std::chrono::high_resolution_clock::now();
        const auto seedGen = static_cast<unsigned int>(now.time_since_epoch().count());
        std::random_device rd;
        
        return std::mt19937(seedGen ^ rd());
    }();

    std::uniform_int_distribution<int> distrib(1, 100);
    int randomVal = distrib(randomized);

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

void Room::forceType(RoomType type){ roomType = type; }

std::string Room::readTypeName() const { return RoomTypeToString.at(roomType); }

int Room::getX() const { return x; }

int Room::getY() const { return y; }