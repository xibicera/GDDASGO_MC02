#pragma once
#include "pch.h"

class Room
{
private:
    string roomType;

public:
    Room();
    Room(string roomType);
    string randomizedType();
};