/**
 * @file trie_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief DomainException class header file
 */

#ifndef TRIE_EXCEPTION_HPP
#define TRIE_EXCEPTION_HPP

#include <exception>
#include <string>

class DomainException : public std::exception {
private:
    std::string m_message;

public:
    DomainException(const std::string &msg):
        m_message(msg) {}

    const char* what() const noexcept override {
        return m_message.c_str();
    }
};

#endif