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

/**
 * @def QR_MASK
 * @def OPCODE_MASK
 * @def AA_MASK
 * @def TC_MASK
 * @def RD_MASK
 * @def RA_MASK
 * @def Z_MASK
 * @def RCODE_MASK
 * 
 * @brief Masks for header flags fields
 */
#define QR_MASK     0x8000
#define OPCODE_MASK 0x7800
#define AA_MASK     0x0400
#define TC_MASK     0x2000
#define RD_MASK     0x0100
#define RA_MASK     0x0080
#define Z_MASK      0x0040
#define RCODE_MASK  0x000F

/**
 * @class Message
 * @brief Handles parsing and constructing DNS messages.
 *
 * The Message class represents a DNS message, including its header.
 * It provides methods to parse, access, and modify DNS message fields.
 */
class Message {
private:
    /**
     * @struct Header
     * @brief Represents the fixed 12-byte DNS message header.
     *
     * The DNS header contains fields for message identification, flags, 
     * and the count of records in the question, answer, authority, and 
     * additional sections.
     */
    struct Header {
        uint16_t id_{0};
        uint16_t flags_{0};
        uint16_t qdcount_{0};
        uint16_t ancount_{0};
        uint16_t nscount_{0};
        uint16_t arcount_{0};

        /**
         * @brief Constructs a DNS Header by parsing a raw buffer.
         *
         * This constructor reads the first 12 bytes of a DNS message from a buffer
         * and initializes the header fields: ID, flags, question count, answer count,
         * authority count, and additional record count.
         *
         * @param buf Pointer to the buffer containing the DNS message.
         * @param buf_len Length of the buffer in bytes.
         *
         * @throws BufferException if the buffer length is smaller than the expected
         *         DNS header size (12 bytes), indicating insufficient data.
         */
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
        
        /**
         * @brief Copy constructor for the DNS Header.
         *
         * Creates a new Header instance by copying all fields from another Header.
         *
         * @param other Another Header instance to copy from.
         */
        Header(const Header &other) = default;

        /**
         * @brief Default constructor for the DNS Header.
         *
         * Initializes all header fields to default values.
         */
        Header() = default;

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
    /**
     * @brief Size of the fixed DNS header in bytes.
     */
    static constexpr int HEADER_SIZE{12};

    /**
     * @brief Maximum size of a DNS packet in bytes.
     *
     * Typically used for UDP DNS messages.
     */
    static constexpr int PACKET_SIZE{512};

    /**
     * @enum message_type
     * @brief Represents the type of a DNS message.
     */
    enum message_type {
        QUERY, RESPONSE
    };

    /**
     * @enum rcode_type
     * @brief Represents the RCODE (Response Code) field in a DNS header.
     *
     * RCODE indicates the status of a DNS response according to RFC 1035.
     */
    enum rcode_type {
        NOERROR,
        FORMERR,
        SERVFAIL,
        NXDOMAIN,
        NOTIMP,
        REFUSED,
        YXDOMAIN,
        XRRSET,
        NOTAUTH,
        NOTZONE
    };

public:
    /**
     * @brief Constructs a DNS Message by parsing a raw buffer.
     *
     * Initializes the message header by reading the buffer.
     *
     * @param buf Pointer to the buffer containing the DNS message.
     * @param buf_len Length of the buffer in bytes.
     */
    Message(const uint8_t *buf, size_t buf_len)
        : m_header(buf, buf_len) {}

    /**
     * @brief Copy constructor for the DNS Message.
     *
     * Creates a new Message instance by copying the header from another Message.
     *
     * @param other Another Message instance to copy from.
     */
    Message(const Message &other)
        : m_header(other.m_header) {}

    /**
     * @brief Default constructor for the DNS Message.
     *
     * Initializes an empty message with default header values.
     */
    Message() = default;


    /**
     * @brief Extracts the DNS message type (Query or Response) from a raw buffer.
     *
     * @param buffer Pointer to the buffer containing the DNS message.
     * @return 0 if Query, 1 if Response.
     */
    static uint8_t get_type(const uint8_t *buffer) {
        uint16_t flags = ntohs(*(uint16_t*)(buffer + 2));
        uint8_t qr = (flags & QR_MASK) >> 15;

        return qr;
    }

    /**
     * @brief Retrieves the transaction ID (TxID) from a raw DNS buffer.
     *
     * @param buffer Pointer to the buffer containing the DNS message.
     * @param buffer_len Length of the buffer.
     * @return The transaction ID as a 16-bit unsigned integer. Returns 0 if buffer is too small.
     */
    static uint16_t get_txid(const uint8_t *buffer, size_t buffer_len) {
        if (buffer_len < sizeof(uint16_t)){
            Logger::warning("Txid length exceeds received buffer length");
            return 0;
        }

        return ntohs(*(uint16_t*)buffer);
    }

    /**
     * @brief Sets the transaction ID (TxID) in a raw DNS buffer.
     *
     * @param buffer Pointer to the buffer where the DNS message will be modified.
     * @param buffer_len Length of the buffer.
     * @param id Transaction ID to set.
     *
     * If the buffer length is too small, a warning is logged and the function does nothing.
     */
    static void set_txid(uint8_t *buffer, size_t buffer_len, uint16_t id) {
        if (buffer_len < sizeof(uint16_t)) {
            Logger::warning("Txid length exceeds received buffer length");
            return;
        }

        uint16_t net_id = htons(id);

        std::memcpy(buffer, &net_id, sizeof(uint16_t));
    }

    /**
     * @brief Returns the size of the DNS message header.
     *
     * @return Size of the header in bytes.
     */
    virtual size_t get_size() const {
        return m_header_size;
    }

    /**
     * @brief Gets the ID of the DNS message.
     *
     * @return 16-bit transaction ID.
     */
    uint16_t get_id() const {
        return m_header.id();
    }

    /**
     * @brief Sets the ID of the DNS message.
     *
     * @param value 16-bit transaction ID to set.
     */
    void set_id(const uint16_t value) {
        m_header.id(value);
    }

    /**
     * @brief Accessor for the DNS message header.
     *
     * @return Reference to the Header object.
     */
    Header& get_header() {
        return m_header;
    }

    /**
     * @brief Prints the DNS message (implementation-dependent).
     */
    virtual void print() const;

    /**
     * @brief Parses the DNS message and returns the response code (RCODE).
     *
     * @return RCODE of type Message::rcode_type.
     */
    virtual Message::rcode_type parse() const;

    /**
     * @brief Creates a raw buffer containing the DNS message.
     *
     * @return Vector of bytes representing the DNS message.
     */
    virtual std::vector<uint8_t> create_buffer() const;
};

#endif