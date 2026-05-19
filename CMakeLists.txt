cmake_minimum_required(VERSION 3.25)
project(lab5)

set(CMAKE_CXX_STANDARD 17)

add_executable(lab5 bin/main.cpp lib/GameField.cpp lib/Ship.cpp lib/Player.cpp lib/Strategy.cpp)

