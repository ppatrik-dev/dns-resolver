/**
 * @file response.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class source file
 */

#include "../include/dns/response.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/buffer_exception.hpp"

Response::Response(const Query &query, Message::rcode_type rcode): Query(query),
                   m_answer_offset(-1), m_answer_size(0), m_answer_buffer(nullptr) {

    m_header.qr(1);
    m_header.rcode(rcode);
    m_header.ancount(0);
    m_header.nscount(0);
    m_header.arcount(0);
}

Response::Response(const uint8_t *buf, size_t buf_len): Query(buf, buf_len),
                   m_answer_offset(HEADER_SIZE + m_question_size), 
                   m_answer_size(buf_len - m_answer_offset) {

    if (m_answer_offset >= buf_len) {
        throw BufferException("Answer section exceeds received buffer length");
    }

    m_answer_buffer = std::make_unique<uint8_t[]>(m_answer_size);

    std::memcpy(m_answer_buffer.get(), buf + m_answer_offset, m_answer_size);
}

std::vector<uint8_t> Response::create_buffer() const {
    std::vector<uint8_t> buffer(PACKET_SIZE, 0);

    // Header + Question
    auto header_question_buffer = Query::create_buffer();
    size_t header_question_size = HEADER_SIZE + m_question_size;
    std::memcpy(buffer.data(), header_question_buffer.data(), header_question_size);

    if (m_answer_buffer) {
        std::memcpy(buffer.data() + header_question_size, m_answer_buffer.get(), m_answer_size);
    }

    buffer.resize(header_question_size + m_answer_size);

    return buffer;
}

void Response::print() const {
    Query::print();
}