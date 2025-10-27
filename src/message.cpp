/**
 * @file message.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Message class source file
 */

#include <iostream>
#include "message.hpp"
#include "../include/logger.hpp"

std::vector<uint8_t> Message::create_buffer() const {
    std::vector<uint8_t> buffer(m_header_size, 0);

    std::memcpy(buffer.data(), &m_header, m_header_size);

    return buffer;
}

Message::rcode_type Message::parse() const {
    if (m_header.opcode() > 5) {
        Logger::warning("Received message has invalid opcode value " + 
                        std::to_string(m_header.opcode()));

        return Message::FORMERR;
    }

    if (m_header.rcode() > 6) {
        Logger::warning("Received message has invalid rcode value " + 
                        std::to_string(m_header.rcode()));

        return Message::FORMERR;
    }
    
    if (m_header.qdcount() < 1) {
        Logger::warning("Received message does not contain question entry");
        return Message::FORMERR;
    }
    
    if (m_header.qdcount() > 1) {
        Logger::warning("Multiple question entries not supported");
        return Message::NOTIMP;
    }

    return Message::NOERROR;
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