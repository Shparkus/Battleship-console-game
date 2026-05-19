#pragma once
#include "Ship.h"
#include <iostream>

Ship::Ship(int size, bool vertical, uint64_t x, uint64_t y)
    : size(size), vertical(vertical), x(x), y(y) {}

int Ship::GetSize() const {
    return size;
}

bool Ship::GetVertical() const {
    return vertical;
}

std::pair<uint64_t, uint64_t> Ship::GetCoord() const {
    return {x,y};
}