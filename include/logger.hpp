/**
 * @file logger.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Logger class header file
 */

#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>

/**
 * @class Logger
 * @brief Simple logging utility with support for debug, warning, error, and info messages.
 *
 * Provides static methods to print log messages to stdout or stderr.
 * Logging behavior can be controlled via debug_mode and verbose_mode flags.
 */
class Logger {
public:
    /**
     * @brief Enables or disables debug logging.
     */
    inline static bool debug_mode = false;

    /**
     * @brief Enables or disables verbose/info logging.
     */
    inline static bool verbose_mode = false;

public:
    /**
     * @brief Prints a debug message if debug_mode is enabled.
     *
     * @param msg Message string to log.
     */
    inline static void debug(const std::string &msg) {
        if (debug_mode) std::cout << "[DEBUG] " << msg << std::endl;
    }

    /**
     * @brief Prints an informational message if verbose_mode is enabled.
     *
     * @param msg Message string to log.
     */
    inline static void info(const std::string &msg) {
        if (verbose_mode) std::cout << "[INFO] " << msg << std::endl;
    }

    /**
     * @brief Prints a warning message.
     *
     * @param msg Message string to log.
     */
    inline static void warning(const std::string &msg) {
        std::cerr << "[WARNING] " << msg << std::endl;
    }

    /**
     * @brief Prints an error message.
     *
     * @param msg Message string to log.
     */
    inline static void error(const std::string &msg) {
        std::cerr << "[ERROR] " << msg << std::endl;
    }
};

#endif