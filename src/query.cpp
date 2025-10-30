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

std::vector<uint8_t> Query::create_buffer() const {
    std::vector<uint8_t> buffer(PACKET_SIZE, 0);
    size_t pos = 0;
    
    // Header
    auto header_buffer = Message::create_buffer();
    std::memcpy(buffer.data(), header_buffer.data(), m_header_size);
    pos += m_header_size;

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

    if (m_additional_size > 0 && m_additional_buffer) {
        std::memcpy(buffer.data() + pos, m_additional_buffer.get(), m_additional_size);
    } 

    buffer.resize(m_header_size + m_question_size + m_additional_size);

    return buffer;
}

Message::rcode_type Query::parse() const {
    auto rcode = Message::parse();

    if (rcode != Message::NOERROR) return rcode;

    if (m_header.aa() != 0) {
        Logger::warning("Received dns query should not have set AA flag");
        return Message::FORMERR;
    }

    if (m_header.tc() != 0) {
        Logger::warning("Received dns query should not have set TC flag");
        return Message::FORMERR;
    }

    if (m_header.qdcount() > 0 && m_question_size == 0) {
        Logger::warning("Received dns query has qdcount set, but no question entry exists");
        return Message::FORMERR;
    }

    if (m_header.rcode() != 0) {
        Logger::warning("Received dns query must contain rcode NOERROR");
        return Message::FORMERR;
    }

    if (m_question.qtype() == 0 || m_question.qtype() > 0xFFFE) {
        Logger::warning("Received dns query contain invalid qtype value");
        return Message::FORMERR;
    }

    if (m_question.qtype() != 1) {
        Logger::warning("Received dns query must contain record type A");
        return Message::NOTIMP;
    }

    if (m_question.qclass() == 0 || m_question.qclass() > 0x00FF) {
        Logger::warning("Received dns query must contain record type A");
        return Message::FORMERR;
    }

    if (m_question.qclass() != 1) {
        Logger::warning("Received dns query must contain question class IN");
        return Message::NOTIMP;
    }

    return Message::NOERROR;
}

void Query::print() const {
    using namespace std;

    Message::print();

    if (m_question_size > 0) {
        Logger::debug("--- Question Section ---");
        Logger::debug("QNAME: " + m_domain_name);
        Logger::debug("QTYPE: " + to_string(m_question.qtype()));
        Logger::debug("QCLASS: " + to_string(m_question.qclass()));
    }
}