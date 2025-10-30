/**
 * @file query.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class header file
 */

#ifndef QUERY_HPP
#define QUERY_HPP

#include <string>
#include "message.hpp"
#include "../logger.hpp"
#include "exceptions/buffer_exception.hpp"
#include "exceptions/domain_exception.hpp"

class Query : public Message {
public:
    static constexpr int DOMAIN_SIZE{255};
    static constexpr int LABEL_SIZE{63};

private:
    struct Question {
        uint8_t qname_[DOMAIN_SIZE + 1]{}; 
        size_t qname_length_{0};
        uint16_t qtype_{0};
        uint16_t qclass_{0};

        Question(const uint8_t *buf, size_t buf_len, std::string &name) {
            if (buf_len > HEADER_SIZE) {
                size_t pos = HEADER_SIZE;

                name.clear();

                while(pos < buf_len && buf[pos] != 0) {
                    uint8_t len = buf[pos++];

                    if (len > LABEL_SIZE) {
                        throw DomainException("Domain name label exceeds max label length");
                    }

                    if (pos + len > buf_len) {
                        throw BufferException("Domain label exceeds received buffer length");
                    }

                    if (!name.empty()) {
                        name.push_back('.');
                    }

                    name.append((const char*)(buf + pos), len);
                    pos += len;
                }
                
                name.push_back('.');
                pos++;
                if (pos > buf_len) {
                    throw BufferException("Question name exceeds received buffer length");
                }

                qname_length_ = pos - HEADER_SIZE;

                if (qname_length_ > DOMAIN_SIZE) {
                    throw DomainException("Domain name length exceeds max domain length");
                }

                std::memcpy(&qname_, buf + HEADER_SIZE, qname_length_);

                if (pos + 2 > buf_len) {
                    throw BufferException("Question type exceeds received buffer length");
                }

                std::memcpy(&qtype_, buf + pos, 2);
                pos += 2;

                if (pos + 2 > buf_len) {
                    throw BufferException("Question class exceeds received buffer length");
                }

                std::memcpy(&qclass_, buf + pos, 2);
                pos += 2;
            }
        }

        Question(const Question &other) = default;
        Question() = default;

        uint16_t qtype() const { return ntohs(qtype_); }
        uint16_t qclass() const { return ntohs(qclass_); }

        void qtype(uint16_t val) { qtype_ = htons(val); }
        void qclass(uint16_t val) { qclass_ = htons(val); }
    };

protected:
    std::string m_domain_name;
    Question m_question;
    size_t m_question_size{0};
    std::unique_ptr<uint8_t[]> m_additional_buffer;
    size_t m_additional_size{0};

public:
    Query(const uint8_t *buf, size_t buf_len): Message(buf, buf_len), 
        m_question(buf, buf_len, m_domain_name) {
            if (buf_len > HEADER_SIZE) {
                m_question_size = m_question.qname_length_ + sizeof(uint16_t)*2;

                if (m_header.arcount() > 0) {
                    size_t header_question_size = HEADER_SIZE + m_question_size;
                    m_additional_size = buf_len - header_question_size;
                    m_additional_buffer = std::make_unique<uint8_t[]>(m_additional_size);

                    if (header_question_size + m_additional_size > buf_len) {
                        throw BufferException("Additional section exceeds received buffer length");
                    }

                    std::memcpy(m_additional_buffer.get(), buf + header_question_size, m_additional_size);
                }
            } 
            else {
                m_question_size = 0;
            }
        }

    Query(const Query &other): Message(other), m_question(other.m_question) {
        m_domain_name = other.m_domain_name;
        m_question_size = other.m_question_size;
        m_additional_size = other.m_additional_size;

        if (other.m_additional_buffer) {
            m_additional_buffer = std::make_unique<uint8_t[]>(m_additional_size);
            std::copy(
                other.m_additional_buffer.get(),
                other.m_additional_buffer.get() + other.m_additional_size,
                m_additional_buffer.get()
            );
        }
    }

    Query() = default;
        
    const std::string& get_domain_name() const {
        return m_domain_name;
    }

    Question& get_question() {
        return m_question;
    }

    virtual size_t get_size() const override{
        return Message::get_size() + m_question_size + m_additional_size;
    }

    Message::rcode_type parse() const override;
    void print() const override;

    virtual std::vector<uint8_t> create_buffer() const override;
};

#endif