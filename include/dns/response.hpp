/**
 * @file response.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class header file
 */

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "../include/dns/resolver.hpp"
#include "query.hpp"
#include "logger.hpp"

class Response {
private:
    std::unique_ptr<Query> m_ptr;

public:
    Response(std::unique_ptr<Query> &&ptr, Message::rcode_type status);
    Response(std::unique_ptr<Query> &&ptr, Message::rcode_type status, uint16_t txid);

    std::unique_ptr<Query>& get_ptr() {
        return m_ptr;
    }

    Query* get() const {
        return m_ptr.get();
    }
};

#endif