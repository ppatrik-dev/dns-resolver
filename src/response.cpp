/**
 * @file response.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class source file
 */

#include "../include/dns/response.hpp"

Response::Response(const Query &query): Query(query), m_answer{} {
    m_header.flags.qr = 1;
    m_header.flags.rcode = 3;
    m_header.ancount = 0;
    m_header.nscount = 0;
    m_header.arcount = 0;
}