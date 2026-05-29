/*
** EPITECH PROJECT, 2025
** G-AIA-500-NCE-5-1-gomoku-8
** File description:
** Logger
*/

#ifndef GOMOKU_UTILS_LOGGER_HPP
#define GOMOKU_UTILS_LOGGER_HPP

#include <string>
#include <iostream>

namespace gomoku {
namespace utils {

/**
 * @brief Simple logging utility
 * 
 * Outputs to stderr to avoid interfering with protocol on stdout
 */
class Logger {
public:
    enum class Level {
        Debug,
        Info,
        Warning,
        Error
    };
    
    static Logger& instance() {
        static Logger logger;
        return logger;
    }
    
    void setLevel(Level level) { level_ = level; }
    Level getLevel() const { return level_; }
    void setEnabled(bool enabled) { enabled_ = enabled; }
    
    void debug(const std::string& msg) { log(Level::Debug, msg); }
    void info(const std::string& msg) { log(Level::Info, msg); }
    void warning(const std::string& msg) { log(Level::Warning, msg); }
    void error(const std::string& msg) { log(Level::Error, msg); }

private:
    Logger() : level_(Level::Warning), enabled_(false) {}
    
    Level level_;
    bool enabled_;
    
    void log(Level level, const std::string& msg) {
        if (!enabled_ || level < level_) return;
        
        const char* prefix = "";
        switch (level) {
            case Level::Debug: prefix = "[DEBUG] "; break;
            case Level::Info: prefix = "[INFO] "; break;
            case Level::Warning: prefix = "[WARN] "; break;
            case Level::Error: prefix = "[ERROR] "; break;
        }
        std::cerr << prefix << msg << std::endl;
    }
};

// Convenience macros
#define LOG_DEBUG(msg) gomoku::utils::Logger::instance().debug(msg)
#define LOG_INFO(msg) gomoku::utils::Logger::instance().info(msg)
#define LOG_WARN(msg) gomoku::utils::Logger::instance().warning(msg)
#define LOG_ERROR(msg) gomoku::utils::Logger::instance().error(msg)

} // namespace utils
} // namespace gomoku

#endif // GOMOKU_UTILS_LOGGER_HPP
