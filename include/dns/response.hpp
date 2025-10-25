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
    // const size_t m_answer_offset{-1};
    // const size_t m_answer_size{0};
    // std::unique_ptr<uint8_t[]> m_answer_buffer;

    size_t m_response_size{0};
    std::unique_ptr<uint8_t[]> m_response_buffer;
    
public:
    Response(const uint8_t *buf, size_t buf_len, const uint16_t txid);
    Response(const Query &query, const Message::rcode_type rcode);
    Response(const Query &query, const Message::rcode_type rcode, const uint16_t txid);

    virtual std::vector<uint8_t> create_buffer() const override;

    virtual void print() const override;
};


#endif