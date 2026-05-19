#pragma once
#include "Strategy.h"

std::pair<uint64_t, uint64_t> Strategy::GetLastShot() {
    return last_shot;
}

OrderedStrategy::OrderedStrategy(uint64_t w, uint64_t h) : width(w), height(h) {}

std::pair<uint64_t, uint64_t> OrderedStrategy::GetNextShot() {
    std::pair<uint64_t, uint64_t> shot = {currentX, currentY};
    if (++currentX >= width) { 
        currentX = 0;
        ++currentY;
    }
    last_shot = shot;
    return shot;
}

CustomStrategy::CustomStrategy(uint64_t w, uint64_t h) : width(w), height(h) {}

std::pair<uint64_t, uint64_t> CustomStrategy::GetNextShot() {
    uint64_t x, y;
    x = rand() % width;
    y = rand() % height;
    while (used_shots.count({x, y})) {
        x = rand() % width;
        y = rand() % height;
    }
    used_shots.insert({x, y});
    last_shot = {x, y};
    return {x, y};
}

