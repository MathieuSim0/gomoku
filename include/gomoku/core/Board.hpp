/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Board
*/

#ifndef GOMOKU_CORE_BOARD_HPP
#define GOMOKU_CORE_BOARD_HPP

#include "Types.hpp"
#include <vector>
#include <memory>

namespace gomoku {
namespace core {

/**
 * @brief Game board representation
 * 
 * Manages the game state, move validation, and win detection.
 * Uses efficient data structures for pattern matching.
 */
class Board {
public:
    explicit Board(int size = DEFAULT_BOARD_SIZE);
    Board(const Board& other) = default;
    Board& operator=(const Board& other) = default;
    
    // Game state management
    void reset();
    bool makeMove(const Position& pos, Cell player);
    bool undoMove(const Position& pos);
    
    // Query methods
    Cell getCell(const Position& pos) const;
    Cell getCell(int x, int y) const;
    int getSize() const { return size_; }
    int getMoveCount() const { return moveCount_; }
    bool isEmpty() const { return moveCount_ == 0; }
    bool isFull() const { return moveCount_ >= size_ * size_; }
    
    // Validation
    bool isValidPosition(const Position& pos) const;
    bool isValidPosition(int x, int y) const;
    bool isValidMove(const Position& pos) const;
    
    // Win detection
    bool isWinningMove(const Position& pos, Cell player) const;
    GameResult checkGameResult() const;
    
    // Move generation
    std::vector<Position> getCandidateMoves(int radius = 2) const;
    
    // Pattern analysis
    int countConsecutive(const Position& pos, int dx, int dy, Cell player) const;

private:
    int size_;
    int moveCount_;
    std::vector<std::vector<Cell>> grid_;
    std::vector<Move> history_;
    
    void initGrid();
};

} // namespace core
} // namespace gomoku

#endif // GOMOKU_CORE_BOARD_HPP
