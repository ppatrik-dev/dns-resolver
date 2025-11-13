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
#include "query.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <chrono>

class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;

    bool m_verbose_mode;
    
    std::string m_server_ip;
    uint16_t m_port;    

    enum ip_version {
        IPv4 = 4, IPv6 = 6
    };

    ip_version m_server_ip_version;
    bool m_resolve_ipv6;

    uint16_t m_id_counter;
    uint32_t m_filtered_counter;
    uint64_t m_request_counter;

    struct sockaddr_in m_res_addr;
    struct sockaddr_in6 m_res_addr6;

    struct sockaddr_storage m_server_addr;
    socklen_t m_server_addr_len;

    int m_sock_ipv4;
    int m_sock_ipv6;
    int m_sock_server;

    static constexpr int RETRY_COUNT{1};
    static constexpr int TIMEOUT_MS{500};

    struct QueryInfo {
        int sock_fd;
        uint16_t orig_txid;
        sockaddr_storage client_addr;
        socklen_t client_addr_len;
        std::unique_ptr<Query> query_ptr;
        std::vector<uint8_t> query_buffer;
        std::chrono::steady_clock::time_point timestamp;
        int retry_count;
    };

    using QueryMap = std::unordered_map<uint16_t, QueryInfo>;
    using QueryIter = QueryMap::iterator;
    using QueryConstIter = QueryMap::const_iterator;

    QueryMap m_pending_queries;

public:
    Resolver(int argc, char **argv)
        : m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())),
          m_verbose_mode(m_opts.get_verbose()), m_port(m_opts.get_port()), 
          m_server_ip_version(IPv4), m_resolve_ipv6(m_opts.get_ip() == IP_V6), 
          m_id_counter(1), m_filtered_counter(0), m_request_counter(0),
          m_res_addr{}, m_res_addr6{}, m_server_addr{},
          m_sock_ipv4(-1), m_sock_ipv6(-1), m_sock_server(-1)
        {
            resolve_server_address();
            create_server_addr_and_socket();
            create_and_bind_resolver_socket();
        }

    ~Resolver() {
        if (m_sock_ipv4 >= 0) close(m_sock_ipv4);
        if (m_sock_ipv6 >= 0) close(m_sock_ipv4);
        if (m_sock_server >= 0) close(m_sock_server);
    }

protected:
    void resolve_server_address();
    void create_server_addr_and_socket();
    void create_and_bind_resolver_socket();

public:
    void listen();
    void check_pending_queries();
    void read_and_process(int sockfd, Message::message_type msg_type);

    void process_query(int sockfd, uint8_t* buffer, size_t buffer_len,
                       const sockaddr_storage &client_addr, socklen_t client_addr_len);
                       
    void process_response(uint8_t* const buffer, size_t buffer_len, 
                          const sockaddr_storage &server_addr);

    void send_error(int sockfd, uint8_t* buffer, size_t buffer_len,
                    const sockaddr_storage &sender_addr, socklen_t sender_addr_len) const;

    bool search_query(uint16_t id, QueryConstIter &iter) const;

    bool send_message(int sockfd, const Message *message,
                      const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const;

    bool send_buffer(int sockfd, uint8_t *buffer, size_t buffer_len,
                     const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const;

    bool auth_server(const sockaddr_storage &sender_addr) const;

    bool get_verbose_mode() const {
        return m_verbose_mode;
    }
};

#endif