/**
 * @file domain_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief DomainException class header file
 */

#ifndef DOMAIN_EXCEPTION_HPP
#define DOMAIN_EXCEPTION_HPP

#include <stdexcept>
#include <string>

/**
 * @class DomainException
 * @brief Exception thrown when an invalid or malformed domain name is encountered.
 *
 * Inherits from std::logic_error and is typically used in DNS query parsing
 * or domain-related operations when a domain does not meet expected rules.
 */
class DomainException : public std::logic_error {
public:
    /**
     * @brief Constructs a DomainException with a descriptive error message.
     *
     * @param msg The error message describing the domain error.
     */
    explicit DomainException(const std::string &msg)
        : std::logic_error(msg) {}
};

#endif