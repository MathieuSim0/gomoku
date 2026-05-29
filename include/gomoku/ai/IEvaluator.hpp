/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** IEvaluator
*/

#ifndef GOMOKU_AI_IEVALUATOR_HPP
#define GOMOKU_AI_IEVALUATOR_HPP

#include "../core/Types.hpp"
#include "../core/Board.hpp"

namespace gomoku {
namespace ai {

/**
 * @brief Interface for board position evaluators
 * 
 * Allows different evaluation strategies to be plugged in.
 */
class IEvaluator {
public:
    virtual ~IEvaluator() = default;
    
    /**
     * @brief Evaluate the board position
     * @param board Current game state
     * @param player Player to evaluate for
     * @return Score (positive = good for player, negative = bad)
     */
    virtual int evaluate(const core::Board& board, core::Cell player) const = 0;
    
    /**
     * @brief Find an immediate winning move
     * @param board Current game state
     * @param player Player to find win for
     * @return Winning position or invalid position if none
     */
    virtual core::Position findWinningMove(const core::Board& board, core::Cell player) const = 0;
    
    /**
     * @brief Find a move to block opponent's win
     * @param board Current game state
     * @param player Player to defend
     * @return Blocking position or invalid position if not needed
     */
    virtual core::Position findBlockingMove(const core::Board& board, core::Cell player) const = 0;
    
    /**
     * @brief Check if opponent has a double threat (unstoppable)
     * @param board Current game state
     * @param player Player to check against
     * @return true if opponent has 2+ winning threats
     */
    virtual bool hasDoubleThreat(const core::Board& board, core::Cell player) const = 0;
};

} // namespace ai
} // namespace gomoku

#endif // GOMOKU_AI_IEVALUATOR_HPP
