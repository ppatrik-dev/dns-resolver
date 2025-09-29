/**
 * @file query.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class source file
 */

#include <iostream>
#include "../include/dns/query.hpp"
#include "../include/exceptions/network_exception.hpp"

void Query::parse() {
    if (header.flags.qr != 0) {
        std::cerr << "Received message is not dns query" << std::endl;
    }

    if (header.qdcount != 1) {
        std::cerr << "Multiple entries in question section not supported" << std::endl;
    }

    if (question.qtype != 1) {
        std::cerr << "Received dns query do not include record type A" << std::endl;
    }

    print();
}

void Query::print() {
    Message::print();

    std::cerr << "\n-- QUESTION --\n";

    std::cerr << "QNAME: " << question.qname << "\n";
    std::cerr << "QTYPE: " << question.qtype << "\n";
    std::cerr << "QCLASS: " << question.qclass << "\n";
}