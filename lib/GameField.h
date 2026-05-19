#pragma once
#include <vector>
#include <iostream>
#include <map>
#include "Ship.h"

class GameField {
private:
    uint64_t width, height;
    std::vector<Ship> ships;
    std::vector<char> field; // '.', 'S', 'X', 'O' (пусто/корабль/попадание/промах)

    size_t index(uint64_t x, uint64_t y) const { return y * width + x; }

public:
    GameField(uint64_t w, uint64_t h);
    ~GameField() = default;
    
    std::vector<Ship> GetShips() const;
    uint64_t GetHeight() const;
    uint64_t GetWidth() const;

    void GenerateShips(const std::map<int, uint64_t>& ship_counts);
    bool PlaceShip(int size, uint64_t x, uint64_t y, bool horizontal);
    bool CanPlaceShip(int size, uint64_t x, uint64_t y, bool horizontal);

    std::string Shot(uint64_t x, uint64_t y);
    void Print() const;
};
