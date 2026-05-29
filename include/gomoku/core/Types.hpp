/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Types
*/

#ifndef GOMOKU_CORE_TYPES_HPP
#define GOMOKU_CORE_TYPES_HPP

#include <cstdint>
#include <utility>
#include <vector>

namespace gomoku {
namespace core {

// Board dimensions
constexpr int DEFAULT_BOARD_SIZE = 20;
constexpr int MIN_BOARD_SIZE = 5;
constexpr int MAX_BOARD_SIZE = 30;

// Cell states
enum class Cell : int8_t {
    Empty = 0,
    Player1 = 1,  // Us
    Player2 = 2   // Opponent
};

// Position on the board
struct Position {
    int x;
    int y;
    
    Position() : x(0), y(0) {}
    Position(int x_, int y_) : x(x_), y(y_) {}
    
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
    
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
    
    static Position invalid() {
        return Position(-1, -1);
    }
    
    bool isValid() const {
        return x >= 0 && y >= 0;
    }
};

// Move in the game
struct Move {
    Position pos;
    Cell player;
    
    Move() : pos(), player(Cell::Empty) {}
    Move(const Position& p, Cell pl) : pos(p), player(pl) {}
    Move(int x, int y, Cell pl) : pos(x, y), player(pl) {}
};

// Game result
enum class GameResult {
    InProgress,  // Game not finished
    Player1Wins, // Player 1 wins
    Player2Wins, // Player 2 wins
    Draw         // Draw
};

// Score values for pattern evaluation
namespace Score {
    constexpr int Infinity = 1000000000;
    constexpr int Win = 100000000;
    constexpr int OpenFour = 1000000;
    constexpr int HalfOpenFour = 10000;
    constexpr int OpenThree = 10000;
    constexpr int HalfOpenThree = 1000;
    constexpr int OpenTwo = 1000;
    constexpr int HalfOpenTwo = 100;
}

}
}

#endif // GOMOKU_CORE_TYPES_HPP
