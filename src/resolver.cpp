/**
 * @file resolver.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class source file
 */

#include <csignal>  
#include <atomic>
#include <iostream>
#include <ifaddrs.h>
#include <net/if.h>
#include <fcntl.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "../include/logger.hpp"
#include "../include/dns/resolver.hpp"
#include "../include/dns/query.hpp"
#include "../include/dns/response.hpp"
#include "../include/exceptions/domain_exception.hpp"
#include "../include/exceptions/network_exception.hpp"
#include "../include/exceptions/option_exception.hpp"

std::atomic<bool> g_terminate(false);

void sigint_handler(int) {
    g_terminate = true;
}

void Resolver::listen() {
    Logger::info("Resolver listening on localhost:" + std::to_string(m_port));
    Logger::info("Requests are upstreamed with IPv" + std::to_string(m_server_ip_version));

    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);

    while (!g_terminate) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(m_sock_ipv4, &fds);
        FD_SET(m_sock_ipv6, &fds);
        FD_SET(m_sock_server, &fds);

        struct timeval tv = { .tv_sec = 0, .tv_usec = 500000 };
        
        int maxfd = std::max(m_sock_ipv4, m_sock_ipv6) + 1;
        int ret = select(maxfd + 1, &fds, nullptr, nullptr, &tv);

        if (ret < 0) {
            if (errno == EINTR) {
                Logger::warning(std::strerror(errno));
                break;
            }
            else {
                throw NetworkException(std::strerror(errno));
            }
        }
        
        if (ret == 0) {
            check_pending_queries();
        }
        else {
            if (FD_ISSET(m_sock_ipv4, &fds)) {
                read_and_process(m_sock_ipv4, Message::QUERY);
            }

            if (FD_ISSET(m_sock_ipv6, &fds)) {
                read_and_process(m_sock_ipv6, Message::QUERY);
            }

            if (FD_ISSET(m_sock_server, &fds)) {
                read_and_process(m_sock_server, Message::RESPONSE);
            }
        }
    }

    Logger::info("Resolver stopped listening");
    Logger::info("Total number of requests: " + std::to_string(m_request_counter));
    Logger::info("Number of filtered requests: " + std::to_string(m_filtered_counter));
}

void Resolver::check_pending_queries() {
    using namespace std::chrono;

    for (auto it = m_pending_queries.begin(); it != m_pending_queries.end(); ) {
        QueryInfo &query_info = it->second;
        auto &query = query_info.query_ptr;

        auto now = steady_clock::now();
        auto elapsed_ms = duration_cast<milliseconds>(now - query_info.timestamp);

        if (elapsed_ms > milliseconds(TIMEOUT_MS)) {
            if (query_info.retry_count < RETRY_COUNT) {
                send_message(m_sock_server, query.get(), m_server_addr, m_server_addr_len);
                
                query_info.retry_count++;
                query_info.timestamp = now;
                
                ++it;
            }
            else {
                Logger::warning("Specified server is not responding to the request with id " + 
                                std::to_string(query_info.orig_txid));

                Response response(std::move(query), Message::SERVFAIL, query_info.orig_txid);
                send_message(query_info.sock_fd, response.get(),
                             query_info.client_addr, query_info.client_addr_len);

                it = m_pending_queries.erase(it);
            }
        }
        else {
            ++it;
        }
    }
}

void Resolver::read_and_process(int sockfd, Message::message_type msg_type) {
    struct sockaddr_storage sender_addr{};
    socklen_t sender_addr_len = sizeof(sender_addr);
    
    uint8_t packet_buffer[Message::PACKET_SIZE];
    int bytes_received;
    
    while (!g_terminate) {
        bytes_received = recvfrom(
            sockfd, packet_buffer, sizeof(packet_buffer) - 1, 
            0, (sockaddr*)&sender_addr, &sender_addr_len
        );

        if (bytes_received < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                break;
            }
            
            Logger::error(std::strerror(errno));
            return;
        }

        packet_buffer[bytes_received] = '\0';

        // if (bytes_received < Message::HEADER_SIZE) {
        //     Logger::warning("Received only " + std::to_string(bytes_received) +
        //                     " bytes, DNS header size is " + 
        //                     std::to_string(Message::HEADER_SIZE) + " bytes");
        //     continue;
        // }

        switch (msg_type) {
            case Message::QUERY:
                process_query(sockfd, packet_buffer, bytes_received, sender_addr, sender_addr_len);
                break;
            
            case Message::RESPONSE:
                process_response(packet_buffer, bytes_received, sender_addr);
                break;
        }
        
    }
}

void Resolver::process_query(int sockfd, uint8_t* buffer, size_t buffer_len,
                             const sockaddr_storage &sender_addr, socklen_t sender_addr_len) {

    if (Message::get_type(buffer) != Message::QUERY) {
        Logger::warning("Expecting dns query but received message is not query");

        Response response(std::make_unique<Message>(), Message::FORMERR);
        send_message(sockfd, response.get(), sender_addr, sender_addr_len);

        return;
    }

    std::unique_ptr<Query> query;
        
    try {
        query = std::make_unique<Query>(buffer, buffer_len);
    }
    catch (const BufferException &e) {
        Logger::warning(e.what());

        send_error(sockfd, buffer, buffer_len, sender_addr, sender_addr_len);
        return;
    }
    catch (const DomainException &e) {
        Logger::warning(e.what());

        send_error(sockfd, buffer, buffer_len, sender_addr, sender_addr_len);
        return;
    }

    auto rcode = query->parse();

    if (rcode != Message::NOERROR) {
        Response response(std::move(query), rcode);
        send_message(sockfd, response.get(), sender_addr, sender_addr_len);
    }
    else {
        bool filtered;
        
        try {
            filtered = m_trie.is_blocked(query->get_domain_name());
        }
        catch (const DomainException &e) {
            Logger::warning(e.what());

            Response response(std::move(query), Message::NXDOMAIN);
            send_message(sockfd, response.get(), sender_addr, sender_addr_len);

            return;
        }

        if (filtered) {
            Logger::info("Domain name " + query->get_domain_name() + " filtered");
            
            Response response(std::move(query), Message::NXDOMAIN);
            send_message(sockfd, response.get(), sender_addr, sender_addr_len);

            m_filtered_counter++;
        }
        else {
            query->print();

            uint16_t txid = query->get_id();
            query->set_id(m_id_counter);
            
            if (send_message(m_sock_server, query.get(), m_server_addr, m_server_addr_len)) {

                m_pending_queries.emplace(
                    m_id_counter, 
                    QueryInfo {
                        .sock_fd = sockfd,
                        .orig_txid = txid,
                        .client_addr = sender_addr,
                        .client_addr_len = sender_addr_len,
                        .query_ptr = std::move(query),
                        .timestamp = std::chrono::steady_clock::now(),
                        .retry_count = 0
                    }
                );
            }

            m_id_counter++;
        }
    }

    m_request_counter++;
}

void Resolver::process_response(uint8_t* buffer, size_t buffer_len,
                                const sockaddr_storage &server_addr) {

    if (auth_server(server_addr)) {
        QueryConstIter iter;
        auto key_id = Message::get_txid(buffer, buffer_len);

        if (search_query(key_id, iter)) {
            const QueryInfo &query_info = iter->second;
  
            Message::set_txid(buffer, buffer_len, query_info.orig_txid);

            if (Message::get_type(buffer) != Message::RESPONSE) {
                Logger::warning("Expecting dns response but received message is not response");

                Response response(std::make_unique<Message>(), Message::FORMERR);
                send_message(query_info.sock_fd, response.get(),
                             query_info.client_addr, query_info.client_addr_len);
            }
            else {
                send_buffer(query_info.sock_fd, buffer, buffer_len,
                            query_info.client_addr, query_info.client_addr_len);
            }
            
            m_pending_queries.erase(iter->first);
        }
        else {
            Logger::warning("Query for received response not found");
        }
    }
    else {
        Logger::warning("Received dns response from unknown server");
    }
}

void Resolver::send_error(int sockfd, uint8_t* buffer, size_t buffer_len,
                          const sockaddr_storage &sender_addr, socklen_t sender_addr_len) const {

    uint16_t txid = Message::get_txid(buffer, buffer_len);
    Response response(std::make_unique<Message>(), Message::FORMERR, txid);
    send_message(sockfd, response.get(), sender_addr, sender_addr_len);
}

bool Resolver::search_query(uint16_t id, QueryConstIter &iter) const{
    iter = m_pending_queries.find(id);

    return (iter != m_pending_queries.end());
}

bool Resolver::send_message(int sockfd, const Message *message, 
                            const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const {

    auto buffer = message->create_buffer();
    
    return send_buffer(sockfd, buffer.data(), buffer.size(), dest_addr, dest_addr_len);
}

bool Resolver::send_buffer(int sockfd, uint8_t *buffer, size_t buffer_len,
                           const sockaddr_storage &dest_addr, socklen_t dest_addr_len) const {
    
    ssize_t sent = sendto(sockfd, buffer, buffer_len, 0, 
        (sockaddr*)&dest_addr, dest_addr_len);

    if (sent < 0) {
        Logger::error(std::strerror(errno));
        return false;
    }

    return true;
}

void Resolver::create_and_bind_resolver_socket() {
    int flags;
    int on = 1;
    int v6only = 1;

    // IPv6
    m_sock_ipv6 = socket(AF_INET6, SOCK_DGRAM, 0);
    if (m_sock_ipv6 < 0) {
        throw NetworkException(std::strerror(errno));
    }

    flags = fcntl(m_sock_ipv6, F_GETFL, 0);
    if (flags < 0) {
        throw NetworkException(std::strerror(errno));
    }
    if (fcntl(m_sock_ipv6, F_SETFL, flags | O_NONBLOCK) < 0) {
        throw NetworkException(std::strerror(errno));
    }

    if (setsockopt(m_sock_ipv6, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
        throw NetworkException(std::strerror(errno));
    }
    if (setsockopt(m_sock_ipv6, IPPROTO_IPV6, IPV6_V6ONLY, &v6only, sizeof(v6only)) < 0) {
        throw NetworkException(std::strerror(errno));
    }

    m_res_addr6.sin6_family = AF_INET6;
    m_res_addr6.sin6_addr = in6addr_any;
    m_res_addr6.sin6_port = htons(m_port);
    
    if (bind(m_sock_ipv6, (sockaddr*)&m_res_addr6, sizeof(m_res_addr6)) < 0) {
        throw NetworkException(std::strerror(errno));
    }

    // IPv4
    m_sock_ipv4 = socket(AF_INET, SOCK_DGRAM, 0);
    if (m_sock_ipv4 < 0) {
        throw NetworkException(strerror(errno));
    }

    flags = fcntl(m_sock_ipv4, F_GETFL, 0);
    if (flags < 0) {
        throw NetworkException(std::strerror(errno));
    }
    if (fcntl(m_sock_ipv4, F_SETFL, flags | O_NONBLOCK) < 0) {
        throw NetworkException(std::strerror(errno));
    }

    if (setsockopt(m_sock_ipv4, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on)) < 0) {
        throw NetworkException(strerror(errno));
    }

    m_res_addr.sin_family = AF_INET;
    m_res_addr.sin_addr.s_addr = INADDR_ANY;
    m_res_addr.sin_port = htons(m_port);
    
    if (bind(m_sock_ipv4, (sockaddr*)&m_res_addr, sizeof(m_res_addr)) < 0) {
        throw NetworkException(std::strerror(errno));
    }
}

void Resolver::create_server_addr_and_socket() {
    struct addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_DGRAM;

    struct addrinfo *result;

    int ret = getaddrinfo(m_server_ip.c_str(), "53", &hints, &result);

    if (ret != 0) {
        throw NetworkException(std::string(gai_strerror(ret)));
    }

    std::memcpy(&m_server_addr, result->ai_addr, result->ai_addrlen);
    m_server_addr_len = result->ai_addrlen;
    
    freeaddrinfo(result);

    m_sock_server = socket(m_server_addr.ss_family, SOCK_DGRAM, 0);

    if (m_sock_server < 0) {
        throw NetworkException(strerror(errno));
    }

    int flags = fcntl(m_sock_server, F_GETFL, 0);
    if (flags < 0) {
        throw NetworkException(std::strerror(errno));
    }
    if (fcntl(m_sock_server, F_SETFL, flags | O_NONBLOCK) < 0) {
        throw NetworkException(std::strerror(errno));
    }
}

void Resolver::resolve_server_address() {
    std::string dest = m_opts.get_server();

    struct sockaddr_in ipv4_addr;
    struct sockaddr_in6 ipv6_addr;

    struct addrinfo *ipv4_addresses{nullptr};
    struct addrinfo *ipv6_addresses{nullptr};
    struct addrinfo hints{};

    if (inet_pton(AF_INET, dest.c_str(), &(ipv4_addr.sin_addr))) {
        m_server_ip = dest;
    }
    else if (inet_pton(AF_INET6, dest.c_str(), &(ipv6_addr.sin6_addr))) {
        m_server_ip = dest;
        m_server_ip_version = IPv6;
    }
    else {
        hints.ai_socktype = SOCK_DGRAM;
        hints.ai_family = AF_INET;
        
        int ret = getaddrinfo(dest.c_str(), nullptr, &hints, &ipv4_addresses);
        if (ret != 0) {
            throw NetworkException(std::string(gai_strerror(ret)));
        }

        if (ipv4_addresses != nullptr) {
            char ipv4_buffer[INET_ADDRSTRLEN]{};
            void *addr = &((struct sockaddr_in*)ipv4_addresses->ai_addr)->sin_addr;
            
            if (!inet_ntop(AF_INET, addr, ipv4_buffer, sizeof(ipv4_buffer))) {
                throw NetworkException(std::strerror(errno));
            }

            m_server_ip = ipv4_buffer;
        }

        if (m_resolve_ipv6) {
            hints.ai_family = AF_INET6;
        
            int ret = getaddrinfo(dest.c_str(), nullptr, &hints, &ipv6_addresses);
            if (ret != 0) {
                throw NetworkException(std::string(gai_strerror(ret)));
            }
        
            if (ipv6_addresses != nullptr) {
                char ipv6_buffer[INET6_ADDRSTRLEN]{};
                void *addr = &((struct sockaddr_in6*)ipv6_addresses->ai_addr)->sin6_addr;
                
                if (!inet_ntop(AF_INET6, addr, ipv6_buffer, sizeof(ipv6_buffer))) {
                    throw NetworkException(std::strerror(errno));
                }

                m_server_ip = ipv6_buffer;
                m_server_ip_version = IPv6;
            }
        }
    }

    freeaddrinfo(ipv4_addresses);
    freeaddrinfo(ipv6_addresses);

    if (m_server_ip.empty()) {
        throw OptionException("No IP address resolved for specified server hostname");
    }
}

bool Resolver::auth_server(const sockaddr_storage &sender_addr) const {
    if (sender_addr.ss_family != m_server_addr.ss_family) {
        return false;
    }

    if (sender_addr.ss_family == AF_INET) {
        const sockaddr_in *addr1 = reinterpret_cast<const sockaddr_in*>(&sender_addr);
        const sockaddr_in *addr2 = reinterpret_cast<const sockaddr_in*>(&m_server_addr);

        return (
            addr1->sin_port == addr2->sin_port &&
            addr1->sin_addr.s_addr == addr2->sin_addr.s_addr
        );
    }
    else if (sender_addr.ss_family == AF_INET6) {
        const sockaddr_in6 *addr1 = reinterpret_cast<const sockaddr_in6*>(&sender_addr);
        const sockaddr_in6 *addr2 = reinterpret_cast<const sockaddr_in6*>(&m_server_addr);

        return (
            addr1->sin6_port == addr2->sin6_port &&
            std::memcmp(&addr1->sin6_addr, &addr2->sin6_addr, sizeof(addr1->sin6_addr)) == 0
        );
    }

    return false;
}