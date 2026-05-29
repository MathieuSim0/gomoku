/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** PiskvorkProtocol
*/

#ifndef GOMOKU_PROTOCOL_PISKVORK_HPP
#define GOMOKU_PROTOCOL_PISKVORK_HPP

#include "IProtocolHandler.hpp"
#include "../core/Board.hpp"
#include "../ai/ISearchAlgorithm.hpp"
#include <memory>
#include <sstream>

namespace gomoku {
namespace protocol {

/**
 * @brief Piskvork/Gomocup protocol implementation
 * 
 * Handles all mandatory commands:
 * START, BEGIN, TURN, BOARD, INFO, END, ABOUT
 */
class PiskvorkProtocol : public IProtocolHandler {
public:
    PiskvorkProtocol(std::shared_ptr<ai::ISearchAlgorithm> ai);
    
    std::string processCommand(const std::string& command) override;
    bool shouldEnd() const override { return ended_; }
    const char* getProtocolName() const override { return "Piskvork"; }

private:
    std::shared_ptr<ai::ISearchAlgorithm> ai_;
    core::Board board_;
    core::Cell myPlayer_;
    bool ended_;
    
    // Command handlers
    std::string handleStart(const std::string& args);
    std::string handleBegin();
    std::string handleTurn(const std::string& args);
    std::string handleBoard(std::istream& input);
    std::string handleInfo(const std::string& args);
    std::string handleEnd();
    std::string handleAbout();
    
    // Helpers
    std::string formatMove(const core::Position& pos);
    bool parseCoords(const std::string& s, int& x, int& y);
    core::Cell getOpponent() const;
};

} // namespace protocol
} // namespace gomoku

#endif // GOMOKU_PROTOCOL_PISKVORK_HPP
