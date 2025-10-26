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
#include "exceptions/buffer_exception.hpp"
#include "../logger.hpp"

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
        uint16_t id_{0};
        uint16_t flags_{0};
        uint16_t qdcount_{0};
        uint16_t ancount_{0};
        uint16_t nscount_{0};
        uint16_t arcount_{0};

        Header(const uint8_t *buf, size_t buf_len) {
            if (buf_len < HEADER_SIZE) {
                throw BufferException("Header section exceeds received buffer length");
            }

            std::memcpy(&id_, buf, 2);
            std::memcpy(&flags_, buf + 2, 2);
            std::memcpy(&qdcount_, buf + 4, 2);
            std::memcpy(&ancount_, buf + 6, 2);
            std::memcpy(&nscount_, buf + 8, 2);
            std::memcpy(&arcount_, buf + 10, 2);
        }
        
        Header(const Header &other) = default;
        Header() = default;

        // Getters
        uint16_t id() const { return ntohs(id_); }
        uint16_t flags() const { return ntohs(flags_); }

        uint16_t qr() const { return (flags() & QR_MASK) >> 15; }
        uint16_t opcode() const { return (flags() & OPCODE_MASK) >> 11; }
        uint16_t aa() const { return (flags() & AA_MASK) >> 10; }
        uint16_t tc() const { return (flags() & TC_MASK) >> 9; }
        uint16_t rd() const { return (flags() & RD_MASK) >> 8; }
        uint16_t ra() const { return (flags() & RA_MASK) >> 7; }
        uint16_t z() const { return (flags() & Z_MASK) >> 6; }
        uint16_t rcode() const { return (flags() & RCODE_MASK); }

        uint16_t qdcount() const { return ntohs(qdcount_); }
        uint16_t ancount() const { return ntohs(ancount_); }
        uint16_t nscount() const { return ntohs(nscount_); }
        uint16_t arcount() const { return ntohs(arcount_); }
        
        // Setters
        void id(uint16_t val) { id_ = htons(val); }
        void flags(uint16_t val) { flags_ = htons(val); }

        void qr(uint16_t val) {
            uint16_t value = (flags() & ~QR_MASK) | ((val & 1) << 15);
            flags(value);       
        }

        void opcode(uint16_t val) {
            uint16_t value = (flags() & ~OPCODE_MASK) | ((val & 0xF) << 11);
            flags(value);
        }

        void aa(uint16_t val) {
            uint16_t value = (flags() & ~AA_MASK) | ((val & 1) << 10);
            flags(value);
        }

        void tc(uint16_t val) {
            uint16_t value = (flags() & ~TC_MASK) | ((val & 1) << 9);
            flags(value);
        }

        void rd(uint16_t val) {
            uint16_t value = (flags() & ~RD_MASK) | ((val & 1) << 8);
            flags(value);
        }

        void ra(uint16_t val) {
            uint16_t value = (flags() & ~RA_MASK) | ((val & 1) << 7);
            flags(value);
        }

        void z(uint16_t val) {
            uint16_t value = (flags() & ~Z_MASK) | ((val & 1) << 6);
            flags(value);
        }

        void rcode(uint16_t val) {
            uint16_t value = (flags() & ~RCODE_MASK) | (val & 0xF);
            flags(value);           
        }

        void qdcount(uint16_t val) { qdcount_ = htons(val); }
        void ancount(uint16_t val) { ancount_ = htons(val); }
        void nscount(uint16_t val) { nscount_ = htons(val); }
        void arcount(uint16_t val) { arcount_ = htons(val); }
    };

protected:
    Header m_header;
    size_t m_header_size{HEADER_SIZE};

public:
    static constexpr int HEADER_SIZE{12};
    static constexpr int PACKET_SIZE{512};
    static constexpr int DOMAIN_SIZE{256};

    enum message_type {
        QUERY, RESPONSE
    };

    enum rcode_type {
        NOERROR, 	// DNS Query completed successfully
        FORMERR, 	// DNS Query Format Error
        SERVFAIL, 	// Server failed to complete the DNS request
        NXDOMAIN, 	// Domain name does not exist
        NOTIMP, 	// Function not implemented
        REFUSED, 	// The server refused to answer for the query
        YXDOMAIN, 	// Name that should not exist, does exist
        XRRSET, 	// RRset that should not exist, does exist
        NOTAUTH, 	// Server not authoritative for the zone
        NOTZONE     // Name not in zone
    };

public:
    Message(const uint8_t *buf, size_t buf_len): m_header(buf, buf_len) {}
    Message(const Message &other): m_header(other.m_header) {}
    Message() = default;

    virtual ~Message() = default;

    static message_type get_type(const uint8_t *buffer) {
        uint16_t flags = ntohs(*(uint16_t*)(buffer + 2));
        int qr = (flags & QR_MASK) >> 15;

        return static_cast<message_type>(qr);
    }

    static uint16_t get_txid(const uint8_t *buffer, size_t buffer_len) {
        if (buffer_len < sizeof(uint16_t)){
            Logger::warning("Txid length exceeds received buffer length");
            return 0;
        }

        return ntohs(*(uint16_t*)buffer);
    }

    static void set_txid(uint8_t *buffer, size_t buffer_len, uint16_t id) {
        if (buffer_len < sizeof(uint16_t)) {
            Logger::warning("Txid length exceeds received buffer length");
            return;
        }

        uint16_t net_id = htons(id);

        std::memcpy(buffer, &net_id, sizeof(uint16_t));
    }

    virtual size_t get_size() const {
        return m_header_size;
    }

    uint16_t get_id() const {
        return m_header.id();
    }

    void set_id(const uint16_t value) {
        m_header.id(value);
    }

    Header& get_header() {
        return m_header;
    }

    bool is_valid() const;

    virtual void print() const;
    virtual Message::rcode_type parse() const;

    virtual std::vector<uint8_t> create_buffer() const;
};

#endif