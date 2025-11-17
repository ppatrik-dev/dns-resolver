/**
 * @file option_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief OptionException class header file
 */

#ifndef OPTION_EXCEPTION_HPP
#define OPTION_EXCEPTION_HPP

#include <stdexcept>
#include <string>

/**
 * @class OptionException
 * @brief Exception thrown when invalid or unsupported options are provided.
 *
 * Inherits from std::logic_error and is typically used when command-line
 * arguments or configuration options are invalid or inconsistent.
 */
class OptionException : public std::logic_error {
public:
    /**
     * @brief Constructs an OptionException with a descriptive error message.
     *
     * @param msg The error message describing the option error.
     */
    explicit OptionException(const std::string &msg)
        : std::logic_error(msg) {}
};


#endif