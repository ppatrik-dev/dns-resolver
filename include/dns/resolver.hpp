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

/**
 * @class Resolver
 * @brief Handles DNS resolution using configured options and a domain Trie.
 *
 * The Resolver class is responsible for processing DNS queries and 
 * looking up domain names using a Trie structure. It uses Options 
 * for configuration and behavior control.
 */
class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;
    
    std::string m_server_ip;
    uint16_t m_port;    

    /**
     * @enum ip_version
     * @brief Represents the IP version used in DNS resolution.
     */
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

    /**
     * @brief Number of times a DNS query will be retried on failure.
     */
    static constexpr int RETRY_COUNT{1};

    /**
     * @brief Timeout for a DNS query in milliseconds.
     *
     * This is the duration the Resolver waits for a response before retrying or failing.
     */
    static constexpr int TIMEOUT_MS{500};

    /**
     * @struct QueryInfo
     * @brief Stores information about a pending or in-progress DNS query.
     *
     * This struct is used by the Resolver to track queries, including
     * the socket, original transaction ID, client address, query data,
     * timestamp, and retry attempts.
     */
    struct QueryInfo {
        int sock_fd;
        uint16_t orig_txid;
        sockaddr_storage client_addr;
        socklen_t client_addr_len;
        std::unique_ptr<Query> query_ptr;
        std::chrono::steady_clock::time_point timestamp;
        int retry_count;
    };

    using QueryMap = std::unordered_map<uint16_t, QueryInfo>;
    using QueryIter = QueryMap::iterator;
    using QueryConstIter = QueryMap::const_iterator;

    QueryMap m_pending_queries;

public:
    /**
     * @brief Constructs a Resolver instance using command-line arguments.
     *
     * Initializes the Resolver with options, domain Trie, server address,
     * sockets, and counters. Also sets up server resolution and binds
     * the resolver sockets.
     *
     * @param argc Number of command-line arguments.
     * @param argv Array of command-line argument strings.
     *
     * @note This constructor performs the following:
     *       - Initializes configuration options from command-line arguments.
     *       - Loads the domain Trie from the configured file.
     *       - Sets the resolver port and IP version preferences.
     *       - Initializes counters for requests, filtered queries, and IDs.
     *       - Resolves the server address and creates necessary sockets.
     *       - Binds the resolver socket(s) for incoming queries.
     */
    Resolver(int argc, char **argv)
        : m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())),
          m_port(m_opts.get_port()), m_server_ip_version(IPv4), 
          m_resolve_ipv6(m_opts.get_ip() == IP_V6), m_id_counter(1), 
          m_filtered_counter(0), m_request_counter(0),
          m_res_addr{}, m_res_addr6{}, m_server_addr{},
          m_sock_ipv4(-1), m_sock_ipv6(-1), m_sock_server(-1)
        {
            resolve_server_address();
            create_server_addr_and_socket();
            create_and_bind_resolver_socket();
        }

    /**
     * @brief Destructor for the Resolver class.
     *
     * Closes any open sockets associated with the Resolver, including
     * IPv4, IPv6, and server sockets.
     *
     * @note Ensures that system resources are properly released when
     *       the Resolver object is destroyed.
     */
    ~Resolver() {
        if (m_sock_ipv4 >= 0) close(m_sock_ipv4);
        if (m_sock_ipv6 >= 0) close(m_sock_ipv4);
        if (m_sock_server >= 0) close(m_sock_server);
    }

public:
    /**
     * @brief Starts the Resolver’s main loop to listen for incoming DNS queries.
     */
    void listen();

protected:
    /**
     * @brief Resolves the upstream DNS server address.
     *
     * Initializes internal structures to store server addresses for querying.
     */
    void resolve_server_address();

    /**
     * @brief Creates the server address structure and corresponding socket.
     */
    void create_server_addr_and_socket();

    /**
     * @brief Creates and binds the resolver’s listening socket(s).
     */
    void create_and_bind_resolver_socket();

    /**
     * @brief Checks for pending queries and handles timeouts or retries.
     */
    void check_pending_queries();

    /**
     * @brief Reads data from a socket and processes it as a DNS message.
     *
     * @param sockfd Socket file descriptor to read from.
     * @param msg_type Type of message expected (QUERY or RESPONSE).
     */
    void read_and_process(int sockfd, Message::message_type msg_type);

    /**
     * @brief Processes an incoming DNS query from a client.
     *
     * @param sockfd Socket file descriptor used for responding.
     * @param buffer Pointer to the received data buffer.
     * @param buffer_len Length of the received buffer.
     * @param client_addr Address of the client.
     * @param client_addr_len Length of the client address structure.
     */
    void process_query(int sockfd, uint8_t* buffer, size_t buffer_len,
                       const sockaddr_storage &client_addr, socklen_t client_addr_len);

    /**
     * @brief Processes a DNS response received from an upstream server.
     *
     * @param buffer Pointer to the received response buffer.
     * @param buffer_len Length of the received buffer.
     * @param server_addr Address of the server that sent the response.
     */
    void process_response(uint8_t* const buffer, size_t buffer_len, 
                          const sockaddr_storage &server_addr);

    /**
     * @brief Sends an error message back to the client.
     *
     * @param sockfd Socket file descriptor to send from.
     * @param buffer Pointer to the original message buffer.
     * @param buffer_len Length of the buffer.
     * @param sender_addr Address of the recipient.
     * @param sender_addr_len Length of the recipient address structure.
     */
    void send_error(int sockfd, uint8_t* buffer, size_t buffer_len,
                    const sockaddr_storage &sender_addr, socklen_t sender_addr_len) const;

    /**
     * @brief Searches for a pending query by transaction ID.
     *
     * @param id Transaction ID to search for.
     * @param iter Iterator to store the found query.
     * @return true if the query is found, false otherwise.
     */
    bool search_query(uint16_t id, QueryConstIter &iter) const;

    /**
     * @brief Sends a DNS Message to a specified destination address.
     *
     * @param sockfd Socket file descriptor to send from.
     * @param message Pointer to the Message object to send.
     * @param dest_addr Destination address.
     * @param dest_addr_len Length of the destination address structure.
     * @return true if the message was sent successfully, false otherwise.
     */
    bool send_message(int sockfd, const Message *message,
                      const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const;

    /**
     * @brief Sends a raw buffer to a specified destination address.
     *
     * @param sockfd Socket file descriptor to send from.
     * @param buffer Pointer to the buffer to send.
     * @param buffer_len Length of the buffer.
     * @param dest_addr Destination address.
     * @param dest_addr_len Length of the destination address structure.
     * @return true if the buffer was sent successfully, false otherwise.
     */
    bool send_buffer(int sockfd, uint8_t *buffer, size_t buffer_len,
                     const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const;

    /**
     * @brief Checks if the sender address is an authorized upstream server.
     *
     * @param sender_addr Address of the sender to verify.
     * @return true if the sender is authorized, false otherwise.
     */
    bool auth_server(const sockaddr_storage &sender_addr) const;
};

#endif