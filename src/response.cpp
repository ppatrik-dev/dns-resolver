/**
 * @file response.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class source file
 */

#include "../include/dns/response.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/buffer_exception.hpp"

// Response::Response(const Query &query, const Message::rcode_type rcode): Query(query) {
//     m_header.qr(1);
//     m_header.rcode(rcode);
//     m_header.ancount(0);
//     m_header.nscount(0);
//     m_header.arcount(0);
// }

// Response::Response(const Query &query, const Message::rcode_type rcode, const uint16_t txid):
//           Response(query, rcode) {

//     m_header.id(txid);
// }

// Response::Response(const uint8_t *buf, size_t buf_len, const uint16_t txid) {
//     if (buf_len < HEADER_SIZE) {
//         throw BufferException("Header size exceeds received buffer length");
//     }

//     m_response_buffer = std::make_unique<uint8_t[]>(buf_len);
//     m_response_size = buf_len;

//     std::memcpy(m_response_buffer.get(), buf, m_response_size);

//     uint16_t net_id = htons(txid);
//     std::memcpy(m_response_buffer.get(), &net_id, sizeof(uint16_t));
// }

// std::vector<uint8_t> Response::create_buffer() const {
//     std::vector<uint8_t> buffer(PACKET_SIZE, 0);

//     if (m_response_size > 0 && m_response_buffer) {
//         std::memcpy(buffer.data(), m_response_buffer.get(), m_response_size);
//         buffer.resize(m_response_size);
//     }
//     else {
//         auto header_question_buffer = Query::create_buffer();
//         size_t header_question_size = HEADER_SIZE + m_question_size;
//         std::memcpy(buffer.data(), header_question_buffer.data(), header_question_size);
//         buffer.resize(header_question_size);
//     }

//     return buffer;
// }

// void Response::print() const {
//     Query::print();
// }