#pragma once
#include <iostream>
#include <vector>

class Ship {
private:
    int size;
    bool vertical;
    uint64_t x, y;

public:
    Ship(int size, bool vertical, uint64_t x, uint64_t y);
    ~Ship() = default;

    int GetSize() const;
    bool GetVertical() const;
    std::pair<uint64_t, uint64_t> GetCoord() const;
};
