/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** MinimaxSearch
*/

#include "gomoku/ai/MinimaxSearch.hpp"
#include <algorithm>

namespace gomoku {
namespace ai {

using namespace core;

MinimaxSearch::MinimaxSearch(std::shared_ptr<IEvaluator> evaluator)
    : evaluator_(std::move(evaluator)) {}

Cell MinimaxSearch::getOpponent(Cell player) const {
    return (player == Cell::Player1) ? Cell::Player2 : Cell::Player1;
}

bool MinimaxSearch::shouldStop() const {
    if (timeLimit_ <= 0) return false;
    
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - startTime_
    ).count();
    
    return elapsed > (timeLimit_ * 9 / 10);
}

int MinimaxSearch::getAdaptiveDepth(const Board& board) const {
    int moves = board.getMoveCount();
    if (moves < 4) return 5;
    if (moves < 12) return 5;
    if (moves < 25) return 4;
    return 4;
}

std::vector<Position> MinimaxSearch::orderMoves(
    Board& board, const std::vector<Position>& moves, Cell player) {
    
    std::vector<std::pair<Position, int>> scoredMoves;
    Cell opponent = getOpponent(player);
    
    for (const auto& move : moves) {
        int score = 0;
        
        board.makeMove(move, player);
        if (board.isWinningMove(move, player)) {
            score = Score::Win;
        }
        board.undoMove(move);
        
        if (score == 0) {
            board.makeMove(move, opponent);
            if (board.isWinningMove(move, opponent)) {
                score = Score::Win - 100;
            }
            board.undoMove(move);
        }
        
        if (score == 0) {
            board.makeMove(move, player);
            if (evaluator_->hasDoubleThreat(board, player)) {
                score = -Score::Win / 3;
            }
            board.undoMove(move);
        }
        
        if (score == 0 || score > -Score::Win / 4) {
            board.makeMove(move, player);
            score = evaluator_->evaluate(board, player);
            board.undoMove(move);
        }
        
        int center = board.getSize() / 2;
        int distFromCenter = std::abs(move.x - center) + std::abs(move.y - center);
        score -= distFromCenter;
        
        scoredMoves.push_back({move, score});
    }
    
    std::sort(scoredMoves.begin(), scoredMoves.end(),
        [](const auto& a, const auto& b) { return a.second > b.second; });
    
    std::vector<Position> result;
    result.reserve(scoredMoves.size());
    for (const auto& [move, score] : scoredMoves) {
        result.push_back(move);
    }
    
    return result;
}

int MinimaxSearch::minimax(Board& board, int depth, int alpha, int beta,
                           Cell currentPlayer, Cell maximizingPlayer, bool isMaximizing) {
    
    GameResult result = board.checkGameResult();
    if (result == GameResult::Player1Wins) {
        return (maximizingPlayer == Cell::Player1) ? Score::Win + depth : -Score::Win - depth;
    } else if (result == GameResult::Player2Wins) {
        return (maximizingPlayer == Cell::Player2) ? Score::Win + depth : -Score::Win - depth;
    }
    
    if (evaluator_->hasDoubleThreat(board, maximizingPlayer)) {
        return -Score::Win / 2;  // Massive penalty
    }
    
    if (depth == 0 || shouldStop()) {
        return evaluator_->evaluate(board, maximizingPlayer);
    }
    
    auto candidates = board.getCandidateMoves(2);
    if (candidates.empty()) return 0;
    
    candidates = orderMoves(board, candidates, currentPlayer);
    
    int maxCandidates = 15;
    if (depth >= 4) maxCandidates = 12;
    if (depth >= 5) maxCandidates = 10;
    
    if (candidates.size() > static_cast<size_t>(maxCandidates)) {
        candidates.resize(maxCandidates);
    }
    
    Cell nextPlayer = getOpponent(currentPlayer);
    
    if (isMaximizing) {
        int maxEval = -Score::Infinity;
        for (const auto& pos : candidates) {
            board.makeMove(pos, currentPlayer);
            int eval = minimax(board, depth - 1, alpha, beta, nextPlayer, maximizingPlayer, false);
            board.undoMove(pos);
            
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = Score::Infinity;
        for (const auto& pos : candidates) {
            board.makeMove(pos, currentPlayer);
            int eval = minimax(board, depth - 1, alpha, beta, nextPlayer, maximizingPlayer, true);
            board.undoMove(pos);
            
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

Position MinimaxSearch::findBestMove(Board& board, Cell player) {
    startTime_ = std::chrono::steady_clock::now();
    
    auto winMove = evaluator_->findWinningMove(board, player);
    if (winMove.isValid()) return winMove;
    
    Cell opponent = getOpponent(player);
    auto blockMove = evaluator_->findBlockingMove(board, player);
    if (blockMove.isValid()) {
        auto candidates = board.getCandidateMoves(2);
        std::vector<Position> blockingMoves;
        
        for (const auto& pos : candidates) {
            if (board.isValidMove(pos)) {
                Board tempBoard = board;
                tempBoard.makeMove(pos, opponent);
                if (tempBoard.isWinningMove(pos, opponent)) {
                    blockingMoves.push_back(pos);
                }
            }
        }
        
        if (blockingMoves.size() == 1) {
            return blockingMoves[0];
        }
        
        if (blockingMoves.size() > 1) {
            int bestScore = -Score::Infinity;
            Position bestBlock = blockingMoves[0];
            
            for (const auto& pos : blockingMoves) {
                board.makeMove(pos, player);
                int score = evaluator_->evaluate(board, player);
                board.undoMove(pos);
                
                if (score > bestScore) {
                    bestScore = score;
                    bestBlock = pos;
                }
            }
            return bestBlock;
        }
    }
    
    auto candidates = board.getCandidateMoves(2);
    
    for (const auto& pos : candidates) {
        board.makeMove(pos, player);
        auto threatMove = evaluator_->findWinningMove(board, player);
        if (threatMove.isValid()) {
            board.makeMove(threatMove, opponent);
            auto secondThreat = evaluator_->findWinningMove(board, player);
            board.undoMove(threatMove);
            if (secondThreat.isValid()) {
                board.undoMove(pos);
                return pos;
            }
        }
        board.undoMove(pos);
    }
    
    if (board.isEmpty()) {
        return Position(board.getSize() / 2, board.getSize() / 2);
    }
    
    if (candidates.empty()) {
        return Position(board.getSize() / 2, board.getSize() / 2);
    }
    
    candidates = orderMoves(board, candidates, player);
    
    int depth = getAdaptiveDepth(board);
    int bestScore = -Score::Infinity;
    Position bestMove = candidates[0];
    
    for (const auto& pos : candidates) {
        if (shouldStop()) break;
        
        board.makeMove(pos, player);
        int score = minimax(board, depth - 1, -Score::Infinity, Score::Infinity, 
                           opponent, player, false);
        board.undoMove(pos);
        
        if (score > bestScore) {
            bestScore = score;
            bestMove = pos;
        }
    }
    
    return bestMove;
}

}
}
