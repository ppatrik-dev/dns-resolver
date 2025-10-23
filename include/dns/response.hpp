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
    std::unique_ptr<uint8_t[]> m_answer_buffer;

public:
    Response(const uint8_t *buf, size_t buf_len);
    Response(const Query &query, Message::rcode_type rcode);

    virtual std::vector<uint8_t> create_buffer() const override;

    virtual void print() const override;
};


#endif