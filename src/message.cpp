/**
 * @file message.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Message class source file
 */

#include <iostream>
#include "message.hpp"
#include "../include/logger.hpp"

std::vector<uint8_t> Message::create_buffer() const {
    if (m_header_size == 0) {
        return {};
    }

    std::vector<uint8_t> buffer(m_header_size, 0);

    std::memcpy(buffer.data(), &m_header, m_header_size);

    return buffer;
}

Message::rcode_type Message::parse() const {
    if (!is_valid()) {
        Logger::warning("Received message is not valid dns query");
        return Message::FORMERR;
    }
    
    if (m_header.qdcount() < 1) {
        Logger::warning("Invalid number of entries in m_question section");
        return Message::FORMERR;
    }
    
    if (m_header.qdcount() > 1) {
        Logger::warning("Multiple entries in m_question section not supported");
        return Message::NOTIMP;
    }

    return Message::NOERROR;
}

Message::message_type Message::get_type(const uint8_t *buffer) {
    uint16_t flags = ntohs(*(uint16_t*)(buffer + 2));
    int qr = (flags & QR_MASK) >> 15;

    return static_cast<message_type>(qr);
}

uint16_t Message::get_txid(const uint8_t *buffer) {
    return ntohs(*(uint16_t*)buffer);
}

bool Message::is_valid() const {
    return !(
        m_header.qr() > 1 ||
        m_header.opcode() > 5 ||
        m_header.rcode() > 6
    );
}

void Message::print() const {
    using namespace std;

    Logger::debug("--- Header Section ---");
    Logger::debug("ID: " + to_string(m_header.id()));

    Logger::debug("QR: " + to_string(m_header.qr()));
    Logger::debug("OPCODE: " + to_string(m_header.opcode()));
    Logger::debug("AA: " + to_string(m_header.aa()));
    Logger::debug("TC: " + to_string(m_header.tc()));
    Logger::debug("RD: " + to_string(m_header.rd()));
    Logger::debug("RA: " + to_string(m_header.ra()));
    Logger::debug("Z: " + to_string(m_header.z()));
    Logger::debug("RCODE: " + to_string(m_header.rcode()));
    
    Logger::debug("QDCOUNT: " + to_string(m_header.qdcount()));
    Logger::debug("ANCOUNT: " + to_string(m_header.ancount()));
    Logger::debug("NSCOUNT: " + to_string(m_header.nscount()));
    Logger::debug("ARCOUNT: " + to_string(m_header.arcount()));
    Logger::debug("--- Header End ---");
}