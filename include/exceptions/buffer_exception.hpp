/**
 * @file buffer_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief BufferException class header file
 */

#ifndef BUFFER_EXCEPTION_HPP
#define BUFFER_EXCEPTION_HPP

#include <stdexcept>
#include <string>

class BufferException : public std::logic_error {
public:
    explicit BufferException(const std::string &msg)
        : std::logic_error(msg) {}
};

#endif