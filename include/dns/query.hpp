/**
 * @file query.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class header file
 */

#ifndef QUERY_HPP
#define QUERY_HPP

#include "message.hpp"

class Query : public Message {
public:
    Query(const uint8_t *buffer): Message(buffer) {} 

    void parse() override;
};

#endif