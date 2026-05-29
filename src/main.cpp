/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** main
*/

#include "gomoku/ai/Evaluator.hpp"
#include "gomoku/ai/MinimaxSearch.hpp"
#include "gomoku/protocol/PiskvorkProtocol.hpp"
#include "gomoku/utils/Logger.hpp"

#include <iostream>
#include <memory>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cout.setf(std::ios::unitbuf);
    
    auto evaluator = std::make_shared<gomoku::ai::PatternEvaluator>();
    auto searchAlgorithm = std::make_shared<gomoku::ai::MinimaxSearch>(evaluator);
    auto protocol = gomoku::protocol::PiskvorkProtocol(searchAlgorithm);
    
    std::string line;
    while (std::getline(std::cin, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ')) {
            line.pop_back();
        }
        
        if (line.empty()) continue;
        
        std::string response = protocol.processCommand(line);
        
        if (!response.empty()) {
            std::cout << response << std::endl;
            std::cout.flush();
        }
        
        if (protocol.shouldEnd()) break;
    }
    
    return 0;
}
