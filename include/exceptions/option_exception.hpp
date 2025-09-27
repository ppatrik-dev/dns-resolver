/**
 * @file option_exception.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief OptionException class header file
 */

#ifndef OPTION_EXCEPTION_HPP
#define OPTION_EXCEPTION_HPP

#include <exception>
#include <string>

class OptionException : public std::exception {
private:
    std::string m_message;

public:
    OptionException(const std::string &msg):
        m_message(msg) {}

    const char* what() const noexcept override {
        return m_message.c_str();
    }
};

#endif