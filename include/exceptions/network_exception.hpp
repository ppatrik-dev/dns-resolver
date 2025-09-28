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

class NetworkException : public std::runtime_error {
public:
    explicit NetworkException(const std::string& msg)
        : std::runtime_error("Network Error: " + msg) {}
};

#endif