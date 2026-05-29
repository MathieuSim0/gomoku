/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** MinimaxSearch
*/

#ifndef GOMOKU_AI_MINIMAX_SEARCH_HPP
#define GOMOKU_AI_MINIMAX_SEARCH_HPP

#include "ISearchAlgorithm.hpp"
#include "IEvaluator.hpp"
#include <chrono>
#include <memory>

namespace gomoku {
namespace ai {

/**
 * @brief Minimax search with Alpha-Beta pruning
 * 
 * Features:
 * - Alpha-Beta pruning for efficiency
 * - Move ordering for better cutoffs
 * - Time management with early termination
 * - Iterative deepening (optional)
 */
class MinimaxSearch : public ISearchAlgorithm {
public:
    explicit MinimaxSearch(std::shared_ptr<IEvaluator> evaluator);
    
    core::Position findBestMove(core::Board& board, core::Cell player) override;
    void setTimeLimit(int milliseconds) override { timeLimit_ = milliseconds; }
    void setMaxDepth(int depth) override { maxDepth_ = depth; }
    const char* getName() const override { return "Minimax with Alpha-Beta"; }

private:
    static constexpr int DEFAULT_DEPTH = 6;
    static constexpr int DEFAULT_TIME_LIMIT = 5000;
    
    std::shared_ptr<IEvaluator> evaluator_;
    int maxDepth_ = DEFAULT_DEPTH;
    int timeLimit_ = DEFAULT_TIME_LIMIT;
    std::chrono::steady_clock::time_point startTime_;
    
    int minimax(core::Board& board, int depth, int alpha, int beta,
                core::Cell currentPlayer, core::Cell maximizingPlayer, bool isMaximizing);
    
    bool shouldStop() const;
    int getAdaptiveDepth(const core::Board& board) const;
    std::vector<core::Position> orderMoves(core::Board& board, 
                                            const std::vector<core::Position>& moves,
                                            core::Cell player);
    
    core::Cell getOpponent(core::Cell player) const;
};

} // namespace ai
} // namespace gomoku

#endif // GOMOKU_AI_MINIMAX_SEARCH_HPP
