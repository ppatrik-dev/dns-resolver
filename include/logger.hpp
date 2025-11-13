/**
 * @file logger.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Logger class header file
 */

#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <iostream>
#include <string>

class Logger {
public:
    inline static bool debug_mode = false;
    inline static bool verbose_mode = false;

public:
    inline static void debug(const std::string &msg) {
        if (debug_mode) std::cout << "[DEBUG] " << msg << std::endl;
    }

    inline static void warning(const std::string &msg) {
        std::cerr << "[WARNING] " << msg << std::endl;
    }

    inline static void error(const std::string &msg) {
        std::cerr << "[ERROR] " << msg << std::endl;
    }

    inline static void info(const std::string &msg) {
        if (verbose_mode) std::cout << "[INFO] " << msg << std::endl;
    }
};

#endif