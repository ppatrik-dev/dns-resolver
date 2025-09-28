/**
 * @file message.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Message class source file
 */

#include <iostream>
#include "message.hpp"

void Message::print() {
    std::cerr << "ID: " << header.id << "\n";
    
    std::cerr << "QR:" << header.flags.qr << "\n";
    std::cerr << "OPCODE: " << header.flags.opcode << "\n";
    std::cerr << "AA: " << header.flags.aa << "\n";
    std::cerr << "TC: " << header.flags.tc << "\n";
    std::cerr << "RD: " << header.flags.rd << "\n";
    std::cerr << "RA: " << header.flags.ra << "\n";
    std::cerr << "Z: " << header.flags.z << "\n";
    std::cerr << "RCODE: " << header.flags.rcode << "\n";
    
    std::cerr << "QDCOUNT: " << header.qdcount << "\n";
    std::cerr << "ANCOUNT: " << header.ancount << "\n";
    std::cerr << "NSCOUNT: " << header.nscount << "\n";
    std::cerr << "ARCOUNT: " << header.arcount << "\n";
}