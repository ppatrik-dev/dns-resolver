/**
 * @file query.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class header file
 */

#ifndef QUERY_HPP
#define QUERY_HPP

#include <string>
#include "message.hpp"

class Query : public Message {
private:
    struct Question {
        std::string qname;
        uint16_t qtype;
        uint16_t qclass;

        Question(const uint8_t *buf, const uint8_t **end) {
            const uint8_t *ptr = buf;
            qname.clear();

            while(*ptr != 0) {
                uint8_t len = *ptr++;

                if (!qname.empty()) {
                    qname.push_back('.');
                }

                qname.append((const char*)ptr, len);
                ptr += len;
            }

            ptr++;

            qtype = ntohs(*((uint16_t*)ptr));
            ptr += 2;

            qclass = ntohs(*((uint16_t*)ptr));
            ptr += 2;

            *end = ptr;
        }

        Question(const Question &other) {
            qname = other.qname;
            qtype = other.qtype;
            qclass = other.qclass;
        }
    };

protected:
    Question m_question;
    const uint8_t *m_ptr;

public:
    Query(const uint8_t *buffer): Message(buffer), 
        m_question(buffer + sizeof(m_header), &m_ptr) {}

    Query(const Query &other): Message(other),
        m_question(other.m_question) {m_ptr = other.m_ptr;}
        
    const std::string& get_domain_name() const {
        return m_question.qname;
    }

    Question get_question() const {
        return m_question;
    }

    void parse() override;
    void print() override;

    virtual std::vector<char> create_buffer() override;
};

#endif