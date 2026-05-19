#pragma once
#include "Player.h"
#include <sstream>

Player::Player(uint64_t w, uint64_t h)
    : field(new GameField(w,h)) {}

Player::~Player(){
    delete field;
    delete strategy;
}

void Player::GenerateRandomGame(){
    srand(time(0));
    uint64_t width = 10 + rand() % 6;  // От 10 до 15
    uint64_t height = 10 + rand() % 6; // От 10 до 15

    if (field) {
        delete field;
    }
    field = new GameField(width, height);

    ship_counts[1] = 2;
    ship_counts[2] = 2;
    ship_counts[3] = 2;
    ship_counts[4] = 1;
    
    (*field).GenerateShips(ship_counts);
}

bool Player::SetRole(const std::string& new_role) {
    if (new_role == "master") {
        role = new_role;
        GenerateRandomGame();
        return true;
    } else if (new_role == "slave") {
        role = new_role;
        return true;
    } else {
        return false;
    }
}

std::string Player::GetRole() const {
    return role;
}

bool Player::SetWidth(uint64_t w) {
    if (role == "master" || game_started) return false;
    field = new GameField(w, (*field).GetHeight());
    return true;
}

uint64_t Player::GetWidth() const {
    return (*field).GetWidth();
}

bool Player::SetHeight(uint64_t h) {
    if (role == "master" || game_started) return false;
    field = new GameField((*field).GetWidth(), h);
    return true;
}

uint64_t Player::GetHeight() const {
    return (*field).GetHeight();
}

bool Player::SetShipCount(int type, uint64_t count) {
    if (game_started || (role == "master") || (type < 1) || (type > 4)) {
        return false;
    }
    ship_counts[type] = count;
    return true;
}

uint64_t Player::GetShipCount(int type) const {
    auto it = ship_counts.find(type);
    if (it != ship_counts.end()) return it->second;
    return 0;
}

std::string Player::ProcessShot(uint64_t x, uint64_t y) {
    if (!(game_started && !my_turn && is_result_set)) {
        return "failed";
    }
    std::string result = (*field).Shot(x,y);
    if (result == "kill") {
        bot_ships_left--;
        return result;
    } else if (result == "hit") {
        return result;
    }
    my_turn = !my_turn;
    return result;
}

bool Player::SetStrategy(const std::string& strat) {
    if (strat == "ordered") {
        strategy_is_custom = false;
        return true;
    } else if (strat == "custom") {
        strategy_is_custom = true;
        return true;
    } else {
        return false;
    }
}

std::pair<bool, std::pair<uint64_t, uint64_t>> Player::MakeShot() {
    if (!(game_started && my_turn && is_result_set)) return {false, {0, 0} };
    is_result_set = false;
    return {true, strategy->GetNextShot()};
}

bool Player::ProcessShotResult(std::string result) {
    if (!(game_started && my_turn && !is_result_set)) {
        return false;
    }
    if (!(result == "kill" || result == "miss" || result == "hit")) {
        return false;
    }
    uint64_t x = strategy->GetLastShot().first;
    uint64_t y = strategy->GetLastShot().second;
    if (result == "kill") {
        enemy_ships_left--;
        is_result_set = true;
        return true;
    } else if (result == "hit") {
        is_result_set = true;
        return true;
    }
    is_result_set = true;
    my_turn = !my_turn;
    return true;
}

bool Player::StartGame() {
    if (game_started) return true;
    if ((*field).GetWidth() == 0 || (*field).GetHeight() == 0 || ship_counts.empty()) {
        return false;
    }
    if (role == "slave") {
        field = new GameField((*field).GetWidth(), (*field).GetHeight());
        (*field).GenerateShips(ship_counts);
        my_turn = false;
        is_result_set = true;
    } else {
        my_turn = true;
        is_result_set = true;
    }
    if (strategy == nullptr) {
        if (strategy_is_custom) {
            strategy = new CustomStrategy((*field).GetWidth(), (*field).GetHeight());
        } else {
            strategy = new OrderedStrategy((*field).GetWidth(), (*field).GetHeight());
        }
    }
    enemy_ships_left = 0;
    for (const auto& count : ship_counts) {
        enemy_ships_left += count.second;
    }
    bot_ships_left = enemy_ships_left;
    game_started = true;
    return true;
}

void Player::StopGame() {
    game_started = false;
    delete field;
    field = nullptr;
}

bool Player::IsGameFinished() const {
    return enemy_ships_left == 0 || bot_ships_left == 0;
}

bool Player::HasWon() const {
    return bot_ships_left == 0;
}

bool Player::HasLost() const {
    return enemy_ships_left == 0;
}

bool Player::Dump(const std::string& path) {
    std::ofstream file(path);
    if (!file) return false;

    file << (*field).GetWidth() << " " << (*field).GetHeight() << "\n";

    for (const auto& ship : (*field).GetShips()) {
        file << int(ship.GetSize()) << " ";
        file << (ship.GetVertical() ? "v" : "h") << " ";
        file << ship.GetCoord().first << " " << ship.GetCoord().second << "\n";
    }

    file.close();
    return true;
}

bool Player::Load(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "0";
        return false;
    }
    std::string line;
    if (!std::getline(file, line)) {
        return false;
    }
    uint64_t width, height;
    std::stringstream ss(line);
    if (!(ss >> width >> height)) { 
        return false;
    }
    if (field){
        delete field;
    }
    field = new GameField(width, height);
    while (std::getline(file, line)) {
        std::stringstream shipStream(line);
        int size;
        uint64_t x, y;
        std::string orientation;
        if (!(shipStream >> size >> orientation >> x >> y)) {
            return false;
        }
        bool horizontal = false;
        if (orientation == "h") {
            bool horizontal = true;
        }
        if (!(*field).PlaceShip(size, x, y, horizontal)) {
            std::cout << "1";
            return false;
        }
    }
    file.close();
    return true;
}

