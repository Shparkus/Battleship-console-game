#pragma once
#include <iostream>
#include <sstream>
#include "../lib/Player.h"

int main() {
    uint64_t width = 0, height = 0;
    Player player(width, height);
    std::string command;
    while (std::getline(std::cin, command)) {
        std::istringstream ss(command);
        std::string cmd;
        ss >> cmd;
        if (cmd == "ping") {
            std::cout << "pong" << std::endl;
        } 
        else if (cmd == "exit") {
            std::cout << "ok" << std::endl;
            break;
        } 
        else if (cmd == "create") {
            std::string role;
            ss >> role;
            std::cout << (player.SetRole(role) ? "ok" : "failed") << std::endl;
        } 
        else if (cmd == "start") {
            if (player.StartGame()) {
                std::cout << "ok" << std::endl;
            } else std::cout << "failed" << std::endl;
        } 
        else if (cmd == "stop") {
            player.StopGame();
            std::cout << "ok" << std::endl;
        } 
        else if (cmd == "set") {
            std::string param;
            ss >> param;
            if (param == "width") {
                uint64_t w;
                ss >> w;
                std::cout << (player.SetWidth(w) ? "ok" : "failed") << std::endl;
            } 
            else if (param == "height") {
                uint64_t h;
                ss >> h;
                std::cout << (player.SetHeight(h) ? "ok" : "failed") << std::endl;
            } 
            else if (param == "count") {
                int type;
                uint64_t count;
                ss >> type >> count;
                std::cout << (player.SetShipCount(type, count) ? "ok" : "failed") << std::endl;
            } 
            else if (param == "strategy") {
                std::string strategy_name;
                ss >> strategy_name;
                std::cout << (player.SetStrategy(strategy_name) ? "ok" : "failed") << std::endl;
            } else if (param == "result") {
                std::string result;
                ss >> result;
                std::cout << (player.ProcessShotResult(result) ? "ok" : "failed") << std::endl;
            }
        } 
        else if (cmd == "get") {
            std::string param;
            ss >> param;
            if (param == "width") {
                std::cout << player.GetWidth() << std::endl;
            } else if (param == "height") {
                std::cout << player.GetHeight() << std::endl;
            } else if (param == "count") {
                uint8_t type;
                ss >> type;
                std::cout << player.GetShipCount(type) << std::endl;
            }
        } 
        else if (cmd == "shot") {
            uint64_t x, y;
            if (ss >> x >> y) {
                std::cout << player.ProcessShot(x,y) << std::endl;
            } else {
                std::pair<bool, std::pair<uint64_t, uint64_t>> result = player.MakeShot();
                if (result.first) {
                    std::cout << result.second.first << " " << result.second.second << std::endl;
                } else {
                    std::cout << "failed" << std::endl;
                }
            }
        }
        else if (cmd == "finished") {
            std::cout << (player.IsGameFinished() ? "yes" : "no") << std::endl;
        } 
        else if (cmd == "win") {
            std::cout << (player.HasWon() ? "yes" : "no") << std::endl;
        } 
        else if (cmd == "lose") {
            std::cout << (player.HasLost() ? "yes" : "no") << std::endl;
        } 
        else if (cmd == "dump") {
            std::string path;
            ss >> path;
            std::cout << (player.Dump(path) ? "ok" : "failed") << std::endl;
        } 
        else if (cmd == "load") {
            std::string path;
            ss >> path;
            std::cout << (player.Load(path) ? "ok" : "failed") << std::endl;
        } else {
            std::cout << "failed" << std::endl;
        }
    }
    return 0;
}
