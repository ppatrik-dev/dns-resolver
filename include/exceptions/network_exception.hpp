/**
 * @file network_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief NetworkException class header file
 */

#ifndef NETWORK_EXCEPTION_HPP
#define NETWORK_EXCEPTION_HPP

#include <stdexcept>
#include <string>
#include <cstring>
#include <cerrno>

/**
 * @class NetworkException
 * @brief Exception thrown for network-related errors, such as socket failures or connection issues.
 *
 * Inherits from std::runtime_error and is typically used when network operations
 * fail during DNS resolution or communication.
 */
class NetworkException : public std::runtime_error {
public:
    /**
     * @brief Constructs a NetworkException with a descriptive error message.
     *
     * @param msg The error message describing the network error.
     */
    explicit NetworkException(const std::string& msg)
        : std::runtime_error(msg) {}
};

#endif