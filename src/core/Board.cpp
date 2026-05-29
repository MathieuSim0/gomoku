/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Board
*/

#include "gomoku/core/Board.hpp"
#include "gomoku/utils/Exceptions.hpp"

namespace gomoku {
namespace core {

Board::Board(int size) : size_(size), moveCount_(0) {
    if (size < MIN_BOARD_SIZE || size > MAX_BOARD_SIZE) {
        throw utils::InvalidBoardSizeException(size);
    }
    initGrid();
}

void Board::initGrid() {
    grid_.assign(size_, std::vector<Cell>(size_, Cell::Empty));
    history_.clear();
    moveCount_ = 0;
}

void Board::reset() {
    initGrid();
}

bool Board::isValidPosition(const Position& pos) const {
    return isValidPosition(pos.x, pos.y);
}

bool Board::isValidPosition(int x, int y) const {
    return x >= 0 && x < size_ && y >= 0 && y < size_;
}

bool Board::isValidMove(const Position& pos) const {
    return isValidPosition(pos) && grid_[pos.y][pos.x] == Cell::Empty;
}

Cell Board::getCell(const Position& pos) const {
    return getCell(pos.x, pos.y);
}

Cell Board::getCell(int x, int y) const {
    if (!isValidPosition(x, y)) {
        return Cell::Empty;
    }
    return grid_[y][x];
}

bool Board::makeMove(const Position& pos, Cell player) {
    if (!isValidMove(pos)) {
        return false;
    }
    grid_[pos.y][pos.x] = player;
    history_.push_back(Move(pos, player));
    moveCount_++;
    return true;
}

bool Board::undoMove(const Position& pos) {
    if (!isValidPosition(pos)) {
        return false;
    }
    grid_[pos.y][pos.x] = Cell::Empty;
    if (!history_.empty() && history_.back().pos == pos) {
        history_.pop_back();
    }
    moveCount_--;
    return true;
}

int Board::countConsecutive(const Position& pos, int dx, int dy, Cell player) const {
    int count = 0;
    int nx = pos.x + dx;
    int ny = pos.y + dy;
    
    while (isValidPosition(nx, ny) && grid_[ny][nx] == player) {
        count++;
        nx += dx;
        ny += dy;
    }
    return count;
}

bool Board::isWinningMove(const Position& pos, Cell player) const {
    static const int dx[] = {1, 0, 1, 1};
    static const int dy[] = {0, 1, 1, -1};
    
    for (int d = 0; d < 4; d++) {
        int count = 1;
        count += countConsecutive(pos, dx[d], dy[d], player);
        count += countConsecutive(pos, -dx[d], -dy[d], player);
        if (count >= 5) {
            return true;
        }
    }
    return false;
}

GameResult Board::checkGameResult() const {
    for (int y = 0; y < size_; y++) {
        for (int x = 0; x < size_; x++) {
            Cell cell = grid_[y][x];
            if (cell != Cell::Empty && isWinningMove(Position(x, y), cell)) {
                return cell == Cell::Player1 ? GameResult::Player1Wins : GameResult::Player2Wins;
            }
        }
    }
    
    if (isFull()) {
        return GameResult::Draw;
    }
    return GameResult::InProgress;
}

std::vector<Position> Board::getCandidateMoves(int radius) const {
    std::vector<Position> candidates;
    std::vector<std::vector<bool>> considered(size_, std::vector<bool>(size_, false));
    
    if (moveCount_ == 0) {
        candidates.push_back(Position(size_ / 2, size_ / 2));
        return candidates;
    }
    
    for (int y = 0; y < size_; y++) {
        for (int x = 0; x < size_; x++) {
            if (grid_[y][x] != Cell::Empty) {
                for (int dy = -radius; dy <= radius; dy++) {
                    for (int dx = -radius; dx <= radius; dx++) {
                        int nx = x + dx;
                        int ny = y + dy;
                        if (isValidPosition(nx, ny) && 
                            grid_[ny][nx] == Cell::Empty && 
                            !considered[ny][nx]) {
                            considered[ny][nx] = true;
                            candidates.push_back(Position(nx, ny));
                        }
                    }
                }
            }
        }
    }
    
    return candidates;
}

}
}
