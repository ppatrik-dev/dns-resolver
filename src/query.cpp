/**
 * @file query.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class source file
 */

#include <iostream>
#include "../include/dns/trie.hpp"
#include "../include/dns/query.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/network_exception.hpp"

std::vector<char> Query::create_buffer() {
    std::vector<char> buffer(PACKET_SIZE, 0);
    size_t pos = 0;
    
    // Header
    auto header_buffer = Message::create_buffer();
    std::memcpy(buffer.data(), header_buffer.data(), HEADER_SIZE);
    pos += HEADER_SIZE;

    // QName
    size_t qname_len = m_question.qname_length_;
    std::memcpy(buffer.data() + pos, m_question.qname_, qname_len);
    pos += qname_len;

    // QType
    size_t qtype_len = sizeof(m_question.qtype_) ;
    std::memcpy(buffer.data() + pos, &m_question.qtype_, qtype_len);
    pos += qtype_len;

    // QClass
    size_t qclass_len = sizeof(m_question.qclass_);
    std::memcpy(buffer.data() + pos, &m_question.qclass_, qclass_len);
    pos += qclass_len;

    size_t question_len = qname_len + qtype_len + qclass_len;
    Logger::debug("QUESTION SIZE: " + std::to_string(question_len));

    buffer.resize(HEADER_SIZE + m_question.qname_length_ + sizeof(uint16_t)*2);
    return buffer;
}

void Query::parse() {
    Message::parse();

    if (m_question.qtype() != 1) {
        Logger::warning("Received dns query must contain record type A");
        return;
    }
}

void Query::print() {
    using namespace std;

    Message::print();

    Logger::debug("--- Question Section ---");
    Logger::debug("QNAME: " + m_domain_name);
    Logger::debug("QTYPE: " + to_string(m_question.qtype()));
    Logger::debug("QCLASS: " + to_string(m_question.qclass()));
}