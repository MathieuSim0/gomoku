/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Evaluator
*/

#ifndef GOMOKU_AI_EVALUATOR_HPP
#define GOMOKU_AI_EVALUATOR_HPP

#include "IEvaluator.hpp"

namespace gomoku {
namespace ai {

/**
 * @brief Pattern-based position evaluator
 * 
 * Scores positions based on consecutive stone patterns:
 * - Open patterns (both ends free)
 * - Half-open patterns (one end blocked)
 * - Closed patterns (both ends blocked)
 */
class PatternEvaluator : public IEvaluator {
public:
    PatternEvaluator() = default;
    
    int evaluate(const core::Board& board, core::Cell player) const override;
    core::Position findWinningMove(const core::Board& board, core::Cell player) const override;
    core::Position findBlockingMove(const core::Board& board, core::Cell player) const override;
    bool hasDoubleThreat(const core::Board& board, core::Cell player) const override;

private:
    struct LineInfo {
        int consecutive;
        bool openLeft;
        bool openRight;
    };
    
    LineInfo analyzeLine(const core::Board& board, const core::Position& pos, 
                         int dx, int dy, core::Cell player) const;
    int scorePattern(int consecutive, bool openLeft, bool openRight) const;
    int evaluateCell(const core::Board& board, const core::Position& pos, core::Cell player) const;
};

} // namespace ai
} // namespace gomoku

#endif // GOMOKU_AI_EVALUATOR_HPP
