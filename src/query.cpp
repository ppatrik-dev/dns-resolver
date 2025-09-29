/**
 * @file query.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class source file
 */

#include <iostream>
#include "../include/dns/query.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/network_exception.hpp"

void Query::parse() {
    if (!Message::is_valid()) {
        Logger::warning("Received message is not valid dns query");
        return;
    }
    
    if (header.qdcount < 1) {
        Logger::warning("Invalid number of entries in question section");
        return;
    }
    
    if (header.qdcount > 1) {
        Logger::warning("Multiple entries in question section not supported");
        return;
    }
    
    if (question.qtype != 1) {
        Logger::warning("Received dns query must contain record type A");
        return;
    }

    print();
}

void Query::print() {
    using namespace std;

    Message::print();

    Logger::debug("--- Question Section ---");
    Logger::debug("QNAME: " + question.qname);
    Logger::debug("QTYPE: " + to_string(question.qtype));
    Logger::debug("QCLASS: " + to_string(question.qclass));
}