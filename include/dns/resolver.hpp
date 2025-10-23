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
#include <chrono>

class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;
    
    std::string m_server_ip;
    uint16_t m_port;    

    enum ip_version {
        IPv4 = 4, IPv6 = 6
    };

    ip_version m_server_ip_version;
    bool m_resolve_ipv6;

    struct sockaddr_in6 m_res_addr;
    struct sockaddr_storage m_server_addr;
    socklen_t m_server_addr_len;
    int m_sockfd;
    
    uint16_t m_id_counter;

    static constexpr int TIMEOUT_MS{500};
    static constexpr int RETRY_COUNT{1};

    struct QueryInfo {
        uint16_t orig_txid;
        sockaddr_storage client_addr;
        socklen_t addr_len;
        std::unique_ptr<uint8_t[]> buffer_ptr;
        size_t buffer_len;
        std::chrono::steady_clock::time_point timestamp;
        int retry_count;
    };
    std::unordered_map<uint16_t, QueryInfo> m_queries_map;

public:
    
public:
    Resolver(int argc, char **argv)
        : m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())),
          m_port(m_opts.get_port()), m_server_ip_version(IPv4),
          m_resolve_ipv6(m_opts.get_ip() == IP_V6),
          m_res_addr{}, m_server_addr{},
          m_sockfd(-1), m_id_counter(0)
        {
            resolve_destination_address();
            create_server_addr();
            create_and_bind_socket();
        }

    ~Resolver() {
        if (m_sockfd >= 0) close(m_sockfd);
    }

protected:
    void resolve_destination_address();
    void create_server_addr();
    void create_and_bind_socket();

public:
    void listen();
    void read_and_process();
    void check_pending_queries();
    void retransmit(QueryInfo &query_info);
    bool send(Message *msg, sockaddr_storage dest_addr, socklen_t dest_addr_len);
    bool send(Message *msg, sockaddr_storage dest_addr, socklen_t dest_addr_len, QueryInfo &query_info);
};

#endif