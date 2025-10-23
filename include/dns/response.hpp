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

class Response : public Query {
private:
    const size_t m_answer_offset;
    const size_t m_answer_size;
    uint8_t *m_answer_buffer;

public:
    Response(const uint8_t *buf, size_t buf_len);
    // Response(const Response &other) = default;

    Response(const Query &query, Message::rcode_type rcode);

    virtual ~Response() {
        if (m_answer_buffer) delete[] m_answer_buffer;
    }

    virtual std::vector<uint8_t> create_buffer() override;

    virtual void print() override;
};


#endif