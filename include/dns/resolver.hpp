/**
 * @file resolver.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class header file
 */

#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include "options.hpp"
#include "trie.hpp"
#include <arpa/inet.h>

class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;

    std::string m_dest_ip;

    int m_sockfd;
    const int m_family;
    const int m_sock_type;
    const int m_protocol;

public:
    Resolver(int argc, char **argv)
        : m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())), 
          m_sockfd(-1), m_family(AF_INET), m_sock_type(SOCK_DGRAM),
          m_protocol(IPPROTO_UDP)
        {
            resolve_destination_address();
            create_socket();
        }

    ~Resolver() {
        if (m_sockfd >= 0) close(m_sockfd);
    }

protected:
    void resolve_destination_address();
    void create_socket();

public:
    void listen();

    const Options& get_options() const {
        return m_opts;
    }

    const Trie& get_trie() const {
        return m_trie;
    }
};

#endif