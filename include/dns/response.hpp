/**
 * @file response.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class header file
 */

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "../include/dns/resolver.hpp"
#include "message.hpp"
#include "logger.hpp"

/**
 * @class Response
 * @brief Wrapper for a DNS message with response status and optional transaction ID.
 *
 * Manages a Message object using a unique pointer and associates it with
 * a response code and optional original transaction ID rewriting.
 */
class Response {
private:
    std::unique_ptr<Message> m_ptr;

public:
    /**
     * @brief Constructs a Response from a Message pointer and response status.
     *
     * @param ptr Unique pointer to a Message object.
     * @param status DNS response code.
     */
    Response(std::unique_ptr<Message> &&ptr, Message::rcode_type status);

    /**
     * @brief Constructs a Response from a Message pointer, response status, and transaction ID.
     *
     * @param ptr Unique pointer to a Message object.
     * @param status DNS response code.
     * @param txid Transaction ID associated with the message.
     */
    Response(std::unique_ptr<Message> &&ptr, Message::rcode_type status, uint16_t txid);

    /**
     * @brief Returns a reference to the internal unique pointer.
     * @return Reference to the managed Message unique_ptr.
     */
    std::unique_ptr<Message>& get_ptr() {
        return m_ptr;
    }

    /**
     * @brief Returns a raw pointer to the managed Message.
     * @return Raw pointer to the Message object.
     */
    Message* get() const {
        return m_ptr.get();
    }
};

#endif