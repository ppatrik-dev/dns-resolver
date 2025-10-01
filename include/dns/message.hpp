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

class Message {
private:
    struct Header {
        uint16_t id;

        struct Flags {
            uint16_t qr     : 1;
            uint16_t opcode : 4;
            uint16_t aa     : 1;
            uint16_t tc     : 1;
            uint16_t rd     : 1;
            uint16_t ra     : 1;
            uint16_t z      : 1;
            uint16_t rcode  : 4;
        } flags;

        uint16_t qdcount;
        uint16_t ancount;
        uint16_t nscount;
        uint16_t arcount;

        Header(const uint8_t *buf) {
            id = ntohs(*(uint16_t*)(buf));

            uint16_t flags_bytes = ntohs(*(uint16_t*)(buf + 2));
            flags.qr             = (flags_bytes & 0x8000) >> 15;
            flags.opcode         = (flags_bytes & 0x7800) >> 11;
            flags.aa             = (flags_bytes & 0x0400) >> 10;
            flags.tc             = (flags_bytes & 0x0200) >> 9;
            flags.rd             = (flags_bytes & 0x0100) >> 8;
            flags.ra             = (flags_bytes & 0x0080) >> 7;
            flags.z              = (flags_bytes & 0x0070) >> 4;
            flags.rcode          = (flags_bytes & 0x000F);

            qdcount = ntohs(*(uint16_t*)(buf + 4));
            ancount = ntohs(*(uint16_t*)(buf + 6));
            nscount = ntohs(*(uint16_t*)(buf + 8));
            arcount = ntohs(*(uint16_t*)(buf + 10));
        }

        Header(const Header &other) {
            id = other.id;
            flags = other.flags;
            qdcount = other.qdcount;
            ancount = other.ancount;
            nscount = other.nscount;
            arcount = other.arcount;
        }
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