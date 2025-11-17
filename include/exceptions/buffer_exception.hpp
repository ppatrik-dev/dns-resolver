/**
 * @file buffer_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief BufferException class header file
 */

#ifndef BUFFER_EXCEPTION_HPP
#define BUFFER_EXCEPTION_HPP

#include <stdexcept>
#include <string>

/**
 * @class BufferException
 * @brief Exception thrown when a buffer operation fails due to insufficient length or invalid access.
 *
 * Inherits from std::logic_error and is typically used in DNS message parsing
 * when the buffer is too small to contain the expected data.
 */
class BufferException : public std::logic_error {
public:
    /**
     * @brief Constructs a BufferException with a descriptive error message.
     *
     * @param msg The error message describing the buffer failure.
     */
    explicit BufferException(const std::string &msg)
        : std::logic_error(msg) {}
};

#endif