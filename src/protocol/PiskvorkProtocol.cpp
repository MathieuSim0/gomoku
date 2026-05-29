/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** PiskvorkProtocol
*/

#include "gomoku/protocol/PiskvorkProtocol.hpp"
#include <iostream>

namespace gomoku {
namespace protocol {

using namespace core;

PiskvorkProtocol::PiskvorkProtocol(std::shared_ptr<ai::ISearchAlgorithm> ai)
    : ai_(std::move(ai)), myPlayer_(Cell::Player1), ended_(false) {}

Cell PiskvorkProtocol::getOpponent() const {
    return (myPlayer_ == Cell::Player1) ? Cell::Player2 : Cell::Player1;
}

std::string PiskvorkProtocol::formatMove(const Position& pos) {
    return std::to_string(pos.x) + "," + std::to_string(pos.y);
}

bool PiskvorkProtocol::parseCoords(const std::string& s, int& x, int& y) {
    size_t comma = s.find(',');
    if (comma == std::string::npos) return false;
    
    try {
        x = std::stoi(s.substr(0, comma));
        y = std::stoi(s.substr(comma + 1));
        return true;
    } catch (...) {
        return false;
    }
}

std::string PiskvorkProtocol::handleStart(const std::string& args) {
    int size = DEFAULT_BOARD_SIZE;
    if (!args.empty()) {
        try {
            size = std::stoi(args);
        } catch (...) {
            return "ERROR unsupported size";
        }
    }
    
    if (size < MIN_BOARD_SIZE || size > MAX_BOARD_SIZE) {
        return "ERROR unsupported size";
    }
    
    board_ = Board(size);
    myPlayer_ = Cell::Player1;
    return "OK";
}

std::string PiskvorkProtocol::handleBegin() {
    myPlayer_ = Cell::Player1;
    auto pos = ai_->findBestMove(board_, myPlayer_);
    board_.makeMove(pos, myPlayer_);
    return formatMove(pos);
}

std::string PiskvorkProtocol::handleTurn(const std::string& args) {
    int x, y;
    if (!parseCoords(args, x, y)) {
        return formatMove(Position(board_.getSize() / 2, board_.getSize() / 2));
    }
    
    Cell opponent = getOpponent();
    board_.makeMove(Position(x, y), opponent);
    
    auto pos = ai_->findBestMove(board_, myPlayer_);
    board_.makeMove(pos, myPlayer_);
    return formatMove(pos);
}

std::string PiskvorkProtocol::handleBoard(std::istream& input) {
    board_.reset();
    std::string line;
    int moveCount = 0;
    
    while (std::getline(input, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }
        while (!line.empty() && line.front() == ' ') {
            line.erase(0, 1);
        }
        
        if (line == "DONE") break;
        
        size_t comma1 = line.find(',');
        size_t comma2 = line.find(',', comma1 + 1);
        
        if (comma1 != std::string::npos && comma2 != std::string::npos) {
            try {
                int x = std::stoi(line.substr(0, comma1));
                int y = std::stoi(line.substr(comma1 + 1, comma2 - comma1 - 1));
                int field = std::stoi(line.substr(comma2 + 1));
                
                if (field == 1 || field == 2) {
                    Cell player = (field == 1) ? Cell::Player1 : Cell::Player2;
                    board_.makeMove(Position(x, y), player);
                    moveCount++;
                }
            } catch (...) {
            }
        }
    }
    
    myPlayer_ = (moveCount % 2 == 0) ? Cell::Player1 : Cell::Player2;
    
    auto pos = ai_->findBestMove(board_, myPlayer_);
    board_.makeMove(pos, myPlayer_);
    return formatMove(pos);
}

std::string PiskvorkProtocol::handleInfo(const std::string& args) {
    std::istringstream iss(args);
    std::string key;
    int value;
    
    if (iss >> key >> value) {
        if (key == "timeout_turn") {
            ai_->setTimeLimit(value);
        } else if (key == "max_depth") {
            ai_->setMaxDepth(value);
        }
    }
    
    return "";
}

std::string PiskvorkProtocol::handleEnd() {
    ended_ = true;
    return "";
}

std::string PiskvorkProtocol::handleAbout() {
    return "name=\"GomokuAI\", version=\"2.0\", author=\"Epitech\", country=\"FR\"";
}

std::string PiskvorkProtocol::processCommand(const std::string& command) {
    std::istringstream iss(command);
    std::string cmd;
    iss >> cmd;
    
    std::string args;
    std::getline(iss, args);
    if (!args.empty() && args[0] == ' ') {
        args = args.substr(1);
    }
    
    if (cmd == "START") return handleStart(args);
    if (cmd == "BEGIN") return handleBegin();
    if (cmd == "TURN") return handleTurn(args);
    if (cmd == "BOARD") return handleBoard(std::cin);
    if (cmd == "INFO") return handleInfo(args);
    if (cmd == "END") return handleEnd();
    if (cmd == "ABOUT") return handleAbout();
    
    return "";
}

}
}
