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
    std::vector<std::string> labels;
    Trie::parse_domain(m_question.qname, labels); 

    for (const auto& label : labels) {
        buffer[pos++] = label.size();
        std::memcpy(buffer.data() + pos, label.data(), label.size());
        pos += label.size();
    }

    buffer[pos++] = 0;

    // QType
    uint16_t qtype_net = htons(m_question.qtype);

    std::memcpy(buffer.data() + pos, &qtype_net, sizeof(qtype_net));
    pos += sizeof(qtype_net);

    // QClass
    uint16_t qclass_net = htons(m_question.qclass);

    std::memcpy(buffer.data() + pos, &qclass_net, sizeof(qclass_net));
    pos += sizeof(qclass_net);

    Logger::debug("Packet size: " + std::to_string(pos));
    return buffer;
}

void Query::parse() {
    Message::parse();

    if (m_question.qtype != 1) {
        Logger::warning("Received dns query must contain record type A");
        return;
    }
}

void Query::print() {
    using namespace std;

    Message::print();

//     Logger::debug("--- Question Section ---");
//     Logger::debug("QNAME: " + m_question.qname);
//     Logger::debug("QTYPE: " + to_string(m_question.qtype));
//     Logger::debug("QCLASS: " + to_string(m_question.qclass));
}