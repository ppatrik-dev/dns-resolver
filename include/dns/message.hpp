/**
 * @file message.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Message class header file
 */

#ifndef MESSAGE_HPP
#define MESSAGE_HPP

#include <stdint.h>
#include <arpa/inet.h>
#include <vector>
#include <cstring>

#define QR_MASK     0x8000
#define OPCODE_MASK 0x7800
#define AA_MASK     0x0400
#define TC_MASK     0x2000
#define RD_MASK     0x0100
#define RA_MASK     0x0080
#define Z_MASK      0x0040
#define RCODE_MASK  0x000F

class Message {
private:
    struct Header {
        uint16_t id_;
        uint16_t flags_;
        uint16_t qdcount_;
        uint16_t ancount_;
        uint16_t nscount_;
        uint16_t arcount_;

        Header(const uint8_t *buf) {
            id_ = ntohs(*(uint16_t*)(buf));
            flags_ = ntohs(*(uint16_t*)(buf + 2));
            qdcount_ = ntohs(*(uint16_t*)(buf + 4));
            ancount_ = ntohs(*(uint16_t*)(buf + 6));
            nscount_ = ntohs(*(uint16_t*)(buf + 8));
            arcount_ = ntohs(*(uint16_t*)(buf + 10));
        }
        
        Header(const Header &other) = default;

        // Getters
        uint16_t id() const { return id_; }

        uint16_t qr() const { return (flags_ & QR_MASK) >> 15; }
        uint16_t opcode() const { return (flags_ & OPCODE_MASK >> 11); }
        uint16_t aa() const { return (flags_ & AA_MASK) >> 10; }
        uint16_t tc() const { return (flags_ & TC_MASK) >> 9; }
        uint16_t rd() const { return (flags_ & RD_MASK) >> 8; }
        uint16_t ra() const { return (flags_ & RA_MASK) >> 7; }
        uint16_t z() const { return (flags_ & Z_MASK) >> 6; }
        uint16_t rcode() const { return (flags_ & RCODE_MASK); }

        uint16_t qdcount() const { return qdcount_; }
        uint16_t ancount() const { return ancount_; }
        uint16_t nscount() const { return nscount_; }
        uint16_t arcount() const { return arcount_; }
        
        // Setters
        void id(uint16_t val) { id_ = val; }

        void qr(uint16_t val) {
            flags_ = (flags_ & ~QR_MASK) | ((val & 1) << 15);
        }

        void opcode(uint16_t val) {
            flags_ = (flags_ & ~OPCODE_MASK) | ((val & 0xF) << 11);
        }

        void aa(uint16_t val) {
            flags_ = (flags_ & ~AA_MASK) | ((val & 1) << 10);
        }

        void tc(uint16_t val) {
            flags_ = (flags_ & ~TC_MASK) | ((val & 1) << 9);
        }

        void rd(uint16_t val) {
            flags_ = (flags_ & ~RD_MASK) | ((val & 1) << 8);
        }

        void ra(uint16_t val) {
            flags_ = (flags_ & ~RA_MASK) | ((val & 1) << 7);
        }

        void z(uint16_t val) {
            flags_ = (flags_ & ~Z_MASK) | ((val & 1) << 6);
        }

        void rcode(uint16_t val) {
            flags_ = (flags_ & ~RCODE_MASK) | (val & 0xF);
        }

        void qdcount(uint16_t val) { qdcount_ = val; }
        void ancount(uint16_t val) { ancount_ = val; }
        void nscount(uint16_t val) { nscount_ = val; }
        void arcount(uint16_t val) { arcount_ = val; }
    };

protected:
    Header m_header;

public:
    static const int HEADER_SIZE{12};
    static const int PACKET_SIZE{512};

    enum message_type {
        QUERY, RESPONSE
    };

public:
    Message(const uint8_t *buffer): m_header(buffer) {}
    Message(const Message &other): m_header(other.m_header) {}

    virtual ~Message() = default;

    Header get_header() const {
        return m_header;
    }

    static message_type get_type(const uint8_t *buffer);
    bool is_valid() const;

    virtual void print();
    virtual void parse();

    virtual std::vector<char> create_buffer();
};

#endif