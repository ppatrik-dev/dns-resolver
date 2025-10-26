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

template <typename T>
class Response {
private:
    size_t m_len{0};
    T m_ptr;
    
public:
    using unique_query_ptr = std::unique_ptr<Query>;
    using unique_buffer_ptr = std::unique_ptr<uint8_t[]>;

    Response(size_t len, unique_buffer_ptr &&ptr, uint16_t id) 
        : m_len(len), m_ptr(std::move(ptr))
    {

        Message::set_txid(m_ptr.get(), id);
    }

    Response(size_t len, unique_query_ptr &&ptr, Message::rcode_type status)
        : m_len(len), m_ptr(std::move(ptr))
    {
        // Query *query = m_ptr->get();

        m_ptr->get_header().qr(1);
        m_ptr->get_header().rcode(status);
        m_ptr->get_header().ancount(0);
        m_ptr->get_header().nscount(0);
        m_ptr->get_header().arcount(0);
    }

    
    size_t get_len() const {
        return m_len;
    }
    
    const T& get_ptr() const {
        return m_ptr;
    }
};

// Response(const uint8_t *buf, size_t buf_len, const uint16_t txid);
// Response(const Query &query, const Message::rcode_type rcode);
// Response(const Query &query, const Message::rcode_type rcode, const uint16_t txid);

#endif