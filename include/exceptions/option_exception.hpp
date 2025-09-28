/**
 * @file option_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief OptionException class header file
 */

#ifndef OPTION_EXCEPTION_HPP
#define OPTION_EXCEPTION_HPP

#include <stdexcept>
#include <string>

class OptionException : public std::logic_error {
public:
    explicit OptionException(const std::string &msg)
        : std::logic_error("Option Error: " + msg) {}
};

#endif