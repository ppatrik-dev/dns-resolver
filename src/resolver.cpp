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
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "../include/logger.hpp"
#include "../include/dns/resolver.hpp"
#include "../include/dns/query.hpp"
#include "../include/dns/response.hpp"
#include "../include/exceptions/network_exception.hpp"
#include "../include/exceptions/option_exception.hpp"

std::atomic<bool> g_terminate(false);

void sigint_handler(int signum) {
    g_terminate = true;
}

bool Resolver::send(Message *msg, sockaddr_in dest_addr) {
    msg->print();

    auto buffer = msg->create_buffer();
    uint8_t *buffer_data = buffer.data();
    size_t buffer_size = buffer.size();

    uint8_t packet_buffer[buffer_size]{0};

    std::memcpy(packet_buffer, buffer_data, buffer_size);

    ssize_t sent = sendto(m_sockfd, packet_buffer, buffer_size, 0, 
        (sockaddr*)&dest_addr, sizeof(dest_addr));

    if (sent < 0) {
        Logger::error(std::strerror(errno));
        return false;
    }

    return true;
}

void Resolver::listen() {
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, nullptr);
    
    struct sockaddr_in client_addr{};
    socklen_t client_addr_len = sizeof(client_addr);
    
    uint8_t packet_buffer[Message::PACKET_SIZE];
    int bytes_received;
    
    while (!g_terminate) {
        bytes_received = recvfrom(
            m_sockfd, packet_buffer, sizeof(packet_buffer)-1, 
            0, (sockaddr*)&client_addr, &client_addr_len
        );

        if (bytes_received < 0) {
            Logger::error(std::strerror(errno));
            continue;
        }

        packet_buffer[bytes_received] = '\0';

        if (bytes_received >= Message::HEADER_SIZE) {
            auto msg_type = Message::get_type(packet_buffer);
            
            if (msg_type == Message::QUERY) {
                auto query = new Query(packet_buffer, bytes_received);
                query->parse();
                query->print();

                auto filtered = m_trie.is_blocked(query->get_domain_name());
                if (filtered) {
                    Logger::warning("Domain name specified in dns query filtered");

                    auto response = new Response(*query);
                    response->print();

                    send(response, client_addr);

                    delete response;
                }
                else {
                    uint16_t query_id = query->get_header().id();
                    query->get_header().id(m_id_counter);

                    if (send(query, m_dest_addr)) {
                        m_queries_map.insert({m_id_counter, 
                            std::make_pair(query_id, client_addr)}
                        );
                    }

                    m_id_counter++;
                }
                
                delete query;
            }
            else if (msg_type == Message::RESPONSE) {
                auto response = new Response(packet_buffer, bytes_received);
                uint16_t resp_id = response->get_header().id();
                auto iter = m_queries_map.find(resp_id);

                if (iter != m_queries_map.end()) {
                    auto [query_id, target_addr] = iter->second;

                    response->get_header().id(query_id);

                    send(response, target_addr);
                }
                else {
                    Logger::warning("Query for received response not found");
                }

                delete response;
            }
        }
    }

    Logger::warning("Resolver stopping to listening");
}

void Resolver::create_and_bind_socket() {
    m_sockfd = socket(m_family, m_sock_type, m_protocol);
    
    if (m_sockfd < 0) {
        throw NetworkException(strerror(errno));
    }

    m_res_addr.sin_family = m_family;
    m_res_addr.sin_addr.s_addr = m_interface;
    m_res_addr.sin_port = htons(m_port);
    
    if (bind(m_sockfd, (sockaddr*)&m_res_addr, sizeof(m_res_addr)) < 0) {
        throw NetworkException(std::strerror(errno));
    }
}

void Resolver::resolve_destination_address() {
    std::string dest = m_opts.get_target();

    struct sockaddr_in ipv4_addr;
    struct sockaddr_in6 ipv6_addr;

    struct addrinfo *ipv4_addresses = nullptr;
    struct addrinfo hints{};

    if (inet_pton(AF_INET6, dest.c_str(), &(ipv6_addr.sin6_addr))) {
        throw OptionException("Please provide IPv4 address");
    }

    if (inet_pton(AF_INET, dest.c_str(), &(ipv4_addr.sin_addr))) {
        m_dest_ip = dest;
    }
    else {
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_DGRAM;
        
        int ret = getaddrinfo(dest.c_str(), nullptr, &hints, &ipv4_addresses);
        if (ret != 0) {
            throw NetworkException(std::string(gai_strerror(ret)));
        }

        if (ipv4_addresses != nullptr) {
            char ipv4_buffer[INET_ADDRSTRLEN];
            void *addr = &((struct sockaddr_in*)ipv4_addresses->ai_addr)->sin_addr;
            
            if (!inet_ntop(AF_INET, addr, ipv4_buffer, sizeof(ipv4_buffer))
            ) {
                throw NetworkException(std::strerror(errno));
            }

            m_dest_ip = ipv4_buffer;
        }
    }

    freeaddrinfo(ipv4_addresses);

    if (m_dest_ip.empty()) {
        throw OptionException("No IP address found for specified dest");
    }
}