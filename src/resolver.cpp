/**
 * @file resolver.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class source file
 */

#include <iostream>
#include <cstring>
#include <ifaddrs.h>
#include <net/if.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "../include/dns/resolver.hpp"
#include "../include/exceptions/network_exception.hpp"
#include "../include/exceptions/option_exception.hpp"

void Resolver::listen() {
   
}

void Resolver::create_and_bind_socket() {
    int m_sockfd = socket(m_family, m_sock_type, m_protocol);
    
    if (m_sockfd < 0) {
        int err = errno;
        throw NetworkException(strerror(err));
    }

    std::memset(&m_res_addr, 0, sizeof(m_res_addr));
    m_res_addr.sin_family = m_family;
    m_res_addr.sin_addr.s_addr = m_interface;
    m_res_addr.sin_port = htons(m_port);

    if (bind(m_sockfd, (struct sockaddr*)&m_res_addr, sizeof(m_res_addr))) {
        throw NetworkException(std::strerror(errno));
    }
}

void Resolver::resolve_destination_address() {
    std::string dest = m_opts.get_target();

    struct sockaddr_in ipv4_addr;
    struct sockaddr_in6 ipv6_addr;

    struct addrinfo *ipv4_addresses = nullptr;
    struct addrinfo hints;

    if (inet_pton(AF_INET6, dest.c_str(), &(ipv6_addr.sin6_addr))) {
        throw OptionException("Please provide IPv4 address");
    }

    if (inet_pton(AF_INET, dest.c_str(), &(ipv4_addr.sin_addr))) {
        m_dest_ip = dest;
    }
    else {
        std::memset(&ipv4_addresses, 0, sizeof(ipv4_addresses));
        std::memset(&hints, 0, sizeof(hints));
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
                std::cerr << "HERE\n";
                int err = errno;
                throw NetworkException(std::strerror(err));
            }

            m_dest_ip = ipv4_buffer;
        }
    }

    freeaddrinfo(ipv4_addresses);

    if (m_dest_ip.empty()) {
        throw OptionException("No IP address found for specified dest");
    }
}