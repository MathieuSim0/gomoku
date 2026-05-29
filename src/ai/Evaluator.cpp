/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Evaluator
*/

#include "gomoku/ai/Evaluator.hpp"

namespace gomoku {
namespace ai {

using namespace core;

PatternEvaluator::LineInfo PatternEvaluator::analyzeLine(
    const Board& board, const Position& pos, int dx, int dy, Cell player) const {
    
    LineInfo info = {1, false, false};
    int size = board.getSize();
    int nx = pos.x + dx;
    int ny = pos.y + dy;

    while (nx >= 0 && nx < size && ny >= 0 && ny < size && 
           board.getCell(nx, ny) == player) {
        info.consecutive++;
        nx += dx;
        ny += dy;
    }
    if (nx >= 0 && nx < size && ny >= 0 && ny < size && 
        board.getCell(nx, ny) == Cell::Empty) {
        info.openRight = true;
    }
    nx = pos.x - dx;
    ny = pos.y - dy;
    while (nx >= 0 && nx < size && ny >= 0 && ny < size && 
           board.getCell(nx, ny) == player) {
        info.consecutive++;
        nx -= dx;
        ny -= dy;
    }
    if (nx >= 0 && nx < size && ny >= 0 && ny < size && 
        board.getCell(nx, ny) == Cell::Empty) {
        info.openLeft = true;
    }
    return info;
}

int PatternEvaluator::scorePattern(int consecutive, bool openLeft, bool openRight) const {
    if (consecutive >= 5) return Score::Win;
    bool fullyOpen = openLeft && openRight;
    bool halfOpen = openLeft || openRight;

    switch (consecutive) {
        case 4: return fullyOpen ? Score::OpenFour : (halfOpen ? Score::HalfOpenFour : 200);
        case 3: return fullyOpen ? Score::OpenThree : (halfOpen ? Score::HalfOpenThree : 50);
        case 2: return fullyOpen ? Score::OpenTwo : (halfOpen ? Score::HalfOpenTwo : 10);
        default: return consecutive;
    }
}

int PatternEvaluator::evaluateCell(const Board& board, const Position& pos, Cell player) const {
    if (board.getCell(pos) != player) return 0;
    int score = 0;
    static const int dx[] = {1, 0, 1, 1};
    static const int dy[] = {0, 1, 1, -1};

    for (int d = 0; d < 4; d++) {
        LineInfo info = analyzeLine(board, pos, dx[d], dy[d], player);
        score += scorePattern(info.consecutive, info.openLeft, info.openRight);
    }
    return score;
}

int PatternEvaluator::evaluate(const Board& board, Cell player) const {
    int myScore = 0;
    int oppScore = 0;
    Cell opponent = (player == Cell::Player1) ? Cell::Player2 : Cell::Player1;
    int size = board.getSize();
    
    int myOpenThrees = 0;
    int myOpenFours = 0;
    int myHalfOpenFours = 0;
    int oppOpenThrees = 0;
    int oppOpenFours = 0;
    int oppHalfOpenFours = 0;

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            Position pos(x, y);
            Cell cell = board.getCell(pos);
            if (cell == player) {
                int cellScore = evaluateCell(board, pos, player);
                myScore += cellScore;
                if (cellScore >= Score::OpenFour) myOpenFours++;
                else if (cellScore >= Score::HalfOpenFour) myHalfOpenFours++;
                else if (cellScore >= Score::OpenThree) myOpenThrees++;
            } else if (cell == opponent) {
                int cellScore = evaluateCell(board, pos, opponent);
                oppScore += cellScore;
                if (cellScore >= Score::OpenFour) oppOpenFours++;
                else if (cellScore >= Score::HalfOpenFour) oppHalfOpenFours++;
                else if (cellScore >= Score::OpenThree) oppOpenThrees++;
            }
        }
    }
    
    if (myOpenFours >= 1) myScore += Score::Win / 2;
    if (myHalfOpenFours >= 2) myScore += Score::OpenFour;
    if (myOpenThrees >= 2) myScore += Score::OpenFour / 2;
    
    if (oppOpenFours >= 1) oppScore += Score::Win / 2;
    if (oppHalfOpenFours >= 2) oppScore += Score::OpenFour;
    if (oppOpenThrees >= 2) oppScore += Score::OpenFour / 2;
    
    return myScore - oppScore * 12 / 10;
}

Position PatternEvaluator::findWinningMove(const Board& board, Cell player) const {
    auto candidates = board.getCandidateMoves(2);
    
    for (const auto& pos : candidates) {
        if (board.isValidMove(pos)) {
            Board tempBoard = board;
            tempBoard.makeMove(pos, player);
            if (tempBoard.isWinningMove(pos, player)) {
                return pos;
            }
        }
    }
    return Position::invalid();
}

Position PatternEvaluator::findBlockingMove(const Board& board, Cell player) const {
    Cell opponent = (player == Cell::Player1) ? Cell::Player2 : Cell::Player1;
    return findWinningMove(board, opponent);
}

bool PatternEvaluator::hasDoubleThreat(const Board& board, Cell player) const {
    Cell opponent = (player == Cell::Player1) ? Cell::Player2 : Cell::Player1;
    
    auto candidates = board.getCandidateMoves(2);
    std::vector<Position> winningMoves;
    
    for (const auto& pos : candidates) {
        if (board.isValidMove(pos)) {
            Board tempBoard = board;
            tempBoard.makeMove(pos, opponent);
            if (tempBoard.isWinningMove(pos, opponent)) {
                winningMoves.push_back(pos);
            }
        }
    }
    
    return winningMoves.size() >= 2;
}

}
}
