/**
 * @file query.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Query class header file
 */

#ifndef QUERY_HPP
#define QUERY_HPP

#include "message.hpp"

class Query : public Message {
protected:
    struct Question {
        std::string qname;
        uint16_t qtype;
        uint16_t qclass;

        Question(const uint8_t *buf) {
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
        }
    };

    Question m_question;

public:
    Query(const uint8_t *buffer): Message(buffer), 
        m_question(buffer + sizeof(m_header)) {}

    const std::string& get_domain_name() const {
        return m_question.qname;
    }

    void parse() override;
    void print() override;
};

#endif