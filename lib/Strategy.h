#pragma once
#include <set>
#include <cstdlib>

class Strategy {
protected:
    std::pair<uint64_t, uint64_t> last_shot = {0, 0};

public:
    std::pair<uint64_t, uint64_t> GetLastShot();
    virtual std::pair<uint64_t, uint64_t> GetNextShot() = 0;
    virtual ~Strategy() = default;
};

class OrderedStrategy : public Strategy {
private:
    uint64_t width, height, currentX = 0, currentY = 0;
public:
    OrderedStrategy(uint64_t w, uint64_t h);
    ~OrderedStrategy() override {};

    std::pair<uint64_t, uint64_t> GetNextShot() override;
};

class CustomStrategy : public Strategy {
private:
    uint64_t width, height;
    std::set<std::pair<uint64_t, uint64_t>> used_shots;
public:
    CustomStrategy(uint64_t w, uint64_t h);
    ~CustomStrategy() override {}

    std::pair<uint64_t, uint64_t> GetNextShot() override;
};