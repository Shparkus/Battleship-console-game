#pragma once
#include "GameField.h"
#include <iostream>
#include <map>

GameField::GameField(uint64_t w, uint64_t h) : width(w), height(h), field(w * h, '.') {}

std::vector<Ship> GameField::GetShips() const {
    return ships;
}

uint64_t GameField::GetHeight() const {
    return height;
}

uint64_t GameField::GetWidth() const {
    return width;
}

void GameField::GenerateShips(const std::map<int, uint64_t>& ship_counts) {
    srand(time(0));

    std::vector<int> shipSizes;
    for (const auto& pair : ship_counts) {
        for (int i = 0; i < pair.second; ++i) {
            shipSizes.push_back(pair.first);
        }
    }

    for (int size : shipSizes) {
        bool placed = false;
        int attempts = 0;
        const int maxAttempts = 1000;

        while (!placed && attempts < maxAttempts) {
            uint64_t x = rand() % width;
            uint64_t y = rand() % height;
            bool horizontal = rand() % 2 == 0;

            if (PlaceShip(size, x, y, !horizontal)) {
                placed = true;
            }
            attempts++;
        }

        if (!placed) {
            std::cerr << "Couldn't place ship with the size " << size << std::endl;
        }
    }
}

bool GameField::PlaceShip(int size, uint64_t x, uint64_t y, bool horizontal) {
    if (!CanPlaceShip(size, x, y, horizontal)) {
        return false;
    }
    for (int i = 0; i < size; ++i) {
        uint64_t placeX = horizontal ? x + i : x;
        uint64_t placeY = horizontal ? y : y + i;
        field[index(placeX, placeY)] = 'S';
    }
    ships.push_back(Ship(size, !horizontal, x, y));
    return true;
}

bool GameField::CanPlaceShip(int size, uint64_t x, uint64_t y, bool horizontal) {
    if (horizontal) {
        if (x + size > width) return false;
    }
    else {
        if (y + size > height) return false;
    }

    for (int i = 0; i < size; ++i) {
        uint64_t checkX = horizontal ? x + i : x;
        uint64_t checkY = horizontal ? y : y + i;

        if (field[index(checkX, checkY)] == 'S') return false;

        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                uint64_t nx = checkX + dx;
                uint64_t ny = checkY + dy;
                if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                    if (field[index(nx, ny)] == 'S') return false;
                }
            }
        }
    }
    return true;
}

std::string GameField::Shot(uint64_t x, uint64_t y) {
    if (x >= width || y >= height) {
        return "failed";
    }
    size_t idx = index(x, y);
    if (field[idx] == 'X' || field[idx] == 'O') {
        return "failed"; 
    }
    if (field[idx] == '.') {
        field[idx] = 'O';
        return "miss";
    }
    field[idx] = 'X';
    for (const auto& ship : ships) {
        bool isSunk = true;
        for (int i = 0; i < ship.GetSize(); ++i) {
            uint64_t x = ship.GetCoord().first;
            uint64_t y = ship.GetCoord().second;

            uint64_t sx = ship.GetVertical() ? x : x + i;
            uint64_t sy = ship.GetVertical() ? y + i : y;

            if (field[index(sx, sy)] != 'X') {
                isSunk = false;
                break;
            }
        }
        if (isSunk) {
            return "kill";
        }
    }
    return "hit";
}

void GameField::Print() const {
    for (uint64_t y = 0; y < height; ++y) {
        for (uint64_t x = 0; x < width; ++x) {
            std::cout << field[index(x, y)] << " "; 
        }
        std::cout << std::endl; 
    }
}