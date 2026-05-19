#pragma once
#include "GameField.h"
#include "Strategy.h"
#include <fstream>
#include <map>

class Player {
private:
    GameField* field;
    bool strategy_is_custom = false;
    Strategy* strategy = nullptr;
    bool game_started = false;
    std::string role;
    bool my_turn;
    bool is_result_set;
    std::map<int, uint64_t> ship_counts;
    uint64_t enemy_ships_left = 0;
    uint64_t bot_ships_left = 0;

    void GenerateRandomGame();

public:
    Player(uint64_t w, uint64_t h);
    ~Player();
    
    bool SetRole(const std::string& new_role);
    std::string GetRole() const;
    
    bool SetWidth(uint64_t w);
    uint64_t GetWidth() const;
    
    bool SetHeight(uint64_t h);
    uint64_t GetHeight() const;

    bool SetShipCount(int type, uint64_t count);
    uint64_t GetShipCount(int type) const;

    bool SetStrategy(const std::string& strat);

    std::string ProcessShot(uint64_t x, uint64_t y);
    std::pair<bool, std::pair<uint64_t, uint64_t>> MakeShot();
    bool ProcessShotResult(std::string result);

    bool StartGame();
    void StopGame();
    
    bool IsGameFinished() const;
    bool HasWon() const;
    bool HasLost() const;

    bool Dump(const std::string& path);
    bool Load(const std::string& path);

};
