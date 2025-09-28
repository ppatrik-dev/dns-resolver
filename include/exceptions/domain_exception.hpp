/**
 * @file domain_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief DomainException class header file
 */

#ifndef DOMAIN_EXCEPTION_HPP
#define DOMAIN_EXCEPTION_HPP

#include <stdexcept>
#include <string>

class DomainException : public std::logic_error {
public:
    explicit DomainException(const std::string &msg)
        : std::logic_error("Domain Error: " + msg) {}
};

#endif