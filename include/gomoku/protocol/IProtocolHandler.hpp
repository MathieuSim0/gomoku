/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** IProtocolHandler
*/

#ifndef GOMOKU_PROTOCOL_IPROTOCOL_HANDLER_HPP
#define GOMOKU_PROTOCOL_IPROTOCOL_HANDLER_HPP

#include <string>

namespace gomoku {
namespace protocol {

/**
 * @brief Interface for game protocol handlers
 * 
 * Supports different protocols (Piskvork, GTP, etc.)
 */
class IProtocolHandler {
public:
    virtual ~IProtocolHandler() = default;
    
    /**
     * @brief Process a command from the game manager
     * @param command The command string
     * @return Response string (empty if no response needed)
     */
    virtual std::string processCommand(const std::string& command) = 0;
    
    /**
     * @brief Check if the game should end
     * @return true if END command was received
     */
    virtual bool shouldEnd() const = 0;
    
    /**
     * @brief Get the protocol name
     * @return Protocol name
     */
    virtual const char* getProtocolName() const = 0;
};

} // namespace protocol
} // namespace gomoku

#endif // GOMOKU_PROTOCOL_IPROTOCOL_HANDLER_HPP
