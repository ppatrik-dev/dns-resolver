/**
 * @file resolver.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class header file
 */

#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include "trie.hpp"
#include "options.hpp"
#include "message.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>

class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;

    struct sockaddr_in m_res_addr;
    struct sockaddr_in m_dest_addr;
    
    std::string m_dest_ip;

    uint16_t m_port;
    int m_sockfd;
    const int m_family;
    const int m_sock_type;
    const int m_protocol;
    const int m_interface;

    std::vector<std::pair<Message*, sockaddr_in>> m_queries;
    
public:
    Resolver(int argc, char **argv)
        : m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())), 
          m_res_addr{}, m_dest_addr{}, m_port(m_opts.get_port()), m_sockfd(-1),
          m_family(AF_INET), m_sock_type(SOCK_DGRAM), 
          m_protocol(IPPROTO_UDP), m_interface(INADDR_ANY)
        {
            resolve_destination_address();
            
            m_dest_addr.sin_family = AF_INET;
            m_dest_addr.sin_addr.s_addr = inet_addr(m_dest_ip.c_str());
            m_dest_addr.sin_port = htons(53);
            
            create_and_bind_socket();
        }

    ~Resolver() {
        if (m_sockfd >= 0) close(m_sockfd);
    }

protected:
    void resolve_destination_address();
    void create_and_bind_socket();

public:
    void listen();
    void send(Message *msg, sockaddr_in dest_addr);

    bool search_query(const uint16_t id, sockaddr_in *addr);

    const Options& get_options() const {
        return m_opts;
    }

    const Trie& get_trie() const {
        return m_trie;
    }
};

#endif