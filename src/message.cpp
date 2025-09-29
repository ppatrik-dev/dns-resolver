/**
 * @file message.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Message class source file
 */

#include <iostream>
#include "message.hpp"
#include "../include/logger.hpp"

Message::message_type Message::get_type(const uint8_t *buffer) {
    uint16_t flags = ntohs(*(uint16_t*)(buffer + 2));
    int qr = (flags & 0x8000) >> 15;

    return static_cast<message_type>(qr);
}

bool Message::is_valid() const {
    return !(
        header.flags.qr > 1 ||
        header.flags.opcode > 5 ||
        header.flags.rcode > 6
    );
}

void Message::print() {
    using namespace std;

    Logger::debug("--- Header Section ---");
    Logger::debug("ID: " + to_string(header.id));

    Logger::debug("QR:" + to_string(header.flags.qr));
    Logger::debug("OPCODE: " + to_string(header.flags.opcode));
    Logger::debug("AA: " + to_string(header.flags.aa));
    Logger::debug("TC: " + to_string(header.flags.tc));
    Logger::debug("RD: " + to_string(header.flags.rd));
    Logger::debug("RA: " + to_string(header.flags.ra));
    Logger::debug("Z: " + to_string(header.flags.z));
    Logger::debug("RCODE: " + to_string(header.flags.rcode));
    
    Logger::debug("QDCOUNT: " + to_string(header.qdcount));
    Logger::debug("ANCOUNT: " + to_string(header.ancount));
    Logger::debug("NSCOUNT: " + to_string(header.nscount));
    Logger::debug("ARCOUNT: " + to_string(header.arcount));
}