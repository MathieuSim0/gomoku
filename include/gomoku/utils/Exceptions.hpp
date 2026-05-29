/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Exceptions
*/

#ifndef GOMOKU_UTILS_EXCEPTIONS_HPP
#define GOMOKU_UTILS_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

namespace gomoku {
namespace utils {

/**
 * @brief Base exception for Gomoku errors
 */
class GomokuException : public std::runtime_error {
public:
    explicit GomokuException(const std::string& msg) 
        : std::runtime_error(msg) {}
};

/**
 * @brief Invalid board operation
 */
class InvalidMoveException : public GomokuException {
public:
    explicit InvalidMoveException(const std::string& msg)
        : GomokuException("Invalid move: " + msg) {}
};

/**
 * @brief Invalid board size
 */
class InvalidBoardSizeException : public GomokuException {
public:
    explicit InvalidBoardSizeException(int size)
        : GomokuException("Invalid board size: " + std::to_string(size)) {}
};

/**
 * @brief Protocol error
 */
class ProtocolException : public GomokuException {
public:
    explicit ProtocolException(const std::string& msg)
        : GomokuException("Protocol error: " + msg) {}
};

} // namespace utils
} // namespace gomoku

#endif // GOMOKU_UTILS_EXCEPTIONS_HPP
