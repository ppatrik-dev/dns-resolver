/**
 * @file response.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class source file
 */

#include "../include/dns/response.hpp"
#include "../include/dns/query.hpp"

Response::Response(std::unique_ptr<Message> &&ptr, Message::rcode_type status): 
        m_ptr(std::move(ptr)) {
    
    m_ptr->get_header().qr(1);
    m_ptr->get_header().rcode(status);
    m_ptr->get_header().ancount(0);
    m_ptr->get_header().nscount(0);
    m_ptr->get_header().arcount(0);
}

Response::Response(std::unique_ptr<Message> &&ptr, Message::rcode_type status, uint16_t txid): 
        Response(std::move(ptr), status) {

    m_ptr->get_header().id(txid);
}

