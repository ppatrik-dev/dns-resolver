/**
 * @file response.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Response class header file
 */

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include "query.hpp"

class Response : public Query {
private:
    struct Answer {
        std::string name;
        uint16_t type;
        uint16_t class_;
        uint32_t ttl;
        uint16_t rdlength;
        uint32_t rdata;

        Answer() = default;

        Answer(const Answer &other) {
            name = other.name;
            type = other.type;
            class_ = other.class_;
            ttl = other.ttl;
            rdlength = other.rdlength;
            rdata = other.rdata;
        }
    };

protected:
    Answer m_answer;

public:
    // Response(const uint8_t *buffer): Query(buffer) {}
    Response(const Response &other): Query(other), 
        m_answer(other.m_answer) {}

    Response(const Query &query);

    Answer get_answer() const {
        return m_answer;
    }
};


#endif