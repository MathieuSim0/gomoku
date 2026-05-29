/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** ISearchAlgorithm
*/

#ifndef GOMOKU_AI_ISEARCH_ALGORITHM_HPP
#define GOMOKU_AI_ISEARCH_ALGORITHM_HPP

#include "../core/Types.hpp"
#include "../core/Board.hpp"
#include <memory>

namespace gomoku {
namespace ai {

class IEvaluator;

/**
 * @brief Interface for search algorithms (Strategy pattern)
 * 
 * Allows swapping between different AI strategies:
 * - Minimax with Alpha-Beta
 * - Monte Carlo Tree Search
 * - Neural Network based
 */
class ISearchAlgorithm {
public:
    virtual ~ISearchAlgorithm() = default;
    
    /**
     * @brief Find the best move for the given player
     * @param board Current game state
     * @param player Player to move
     * @return Best position to play
     */
    virtual core::Position findBestMove(core::Board& board, core::Cell player) = 0;
    
    /**
     * @brief Set the time limit for move calculation
     * @param milliseconds Maximum time to spend
     */
    virtual void setTimeLimit(int milliseconds) = 0;
    
    /**
     * @brief Set the maximum search depth
     * @param depth Maximum depth to search
     */
    virtual void setMaxDepth(int depth) = 0;
    
    /**
     * @brief Get the name of this algorithm
     * @return Algorithm name
     */
    virtual const char* getName() const = 0;
};

} // namespace ai
} // namespace gomoku

#endif // GOMOKU_AI_ISEARCH_ALGORITHM_HPP
