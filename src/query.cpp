/**
 * @file query.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class source file
 */

#include "../include/dns/query.hpp"


void Query::parse() {
    if (header.flags.qr == 0 && header.qdcount > 0) {
        print();
    } 
}