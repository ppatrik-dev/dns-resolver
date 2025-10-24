/**
 * @file query.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class header file
 */

#ifndef QUERY_HPP
#define QUERY_HPP

#include <string>
#include "message.hpp"
#include "exceptions/buffer_exception.hpp"

class Query : public Message {
private:
    struct Question {
        uint8_t qname_[DOMAIN_SIZE]; 
        size_t qname_length_;
        uint16_t qtype_;
        uint16_t qclass_;

        Question(const uint8_t *buf, size_t buf_len, std::string &name) {
            size_t pos = HEADER_SIZE;

            if (pos >= buf_len) {
                throw BufferException("Question section exceeds received buffer length");
            }

            name.clear();

            while(pos < buf_len && buf[pos] != 0) {
                uint8_t len = buf[pos++];

                if (pos + len > buf_len) {
                    throw BufferException("Domain label exceeds received buffer length");
                }

                if (!name.empty()) {
                    name.push_back('.');
                }

                name.append((const char*)(buf + pos), len);
                pos += len;
            }

            pos++;
            qname_length_ = pos - HEADER_SIZE;
            std::memcpy(&qname_, buf + HEADER_SIZE, qname_length_);

            std::memcpy(&qtype_, buf + pos, 2);
            pos += 2;

            std::memcpy(&qclass_, buf + pos, 2);
            pos += 2;
        }

        Question(const Question &other) = default;

        uint16_t qtype() const { return ntohs(qtype_); }
        uint16_t qclass() const { return ntohs(qclass_); }

        void qtype(uint16_t val) { qtype_ = htons(val); }
        void qclass(uint16_t val) { qclass_ = htons(val); }
    };

protected:
    std::string m_domain_name;
    
    Question m_question;

    size_t m_question_size;

public:
    Query(const uint8_t *buf, size_t buf_len): Message(buf, buf_len), 
        m_question(buf, buf_len, m_domain_name) {
            m_question_size = m_question.qname_length_ + sizeof(uint16_t)*2;
        }

    Query(const Query &other): Message(other),
        m_question(other.m_question) {
            m_domain_name = other.m_domain_name;
            m_question_size = other.m_question_size;
        }
        
    const std::string& get_domain_name() const {
        return m_domain_name;
    }

    Question &get_question() {
        return m_question;
    }

    Message::rcode_type parse() const override;
    void print() const override;

    virtual std::vector<uint8_t> create_buffer() const override;
};

#endif