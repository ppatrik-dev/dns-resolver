/**
 * @file options.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Options class source file
 */

#include "../include/dns/options.hpp"
#include "../logger.hpp"
#include "../include/exceptions/option_exception.hpp"
#include <iostream>
#include <cstdlib>
#include <string>

void Options::print_help_message() const {
    std::cout << "DNS Resolver with Domain Filtering\n\n";

    std::cout << "Usage:\n";
    std::cout << "  " << "./dns -s server [-p port] -f filter_file [-i 4|6] [-d] [-v] [-h]\n\n";

    std::cout << "Program options:\n";
    std::cout << "  -s server       Specify the upstream DNS server to forward allowed queries\n";
    std::cout << "  -p port         Optional. Resolver listening port (default: 53)\n";
    std::cout << "  -f filter_file  Path to the file containing blocked domains\n";
    std::cout << "  -i 4|6          Optional. Force IP version for queries: 4 for IPv4, 6 for IPv6\n";
    std::cout << "  -d              Optional. Enable debug mode (prints detailed debug info)\n";
    std::cout << "  -v              Optional. Enable verbose logging (prints query processing info)\n";
    std::cout << "  -h              Show this help message\n\n";

    std::cout << "Example:\n";
    std::cout << "  " << "./dns -s 8.8.8.8 -p 5353 -f blocked_domains.txt\n\n";
}

void Options::parse(int argc, char **argv) {
    int opt = 0;

    while ((opt = getopt(argc, argv, ":s:p:f:i:r:t:dvh")) != -1) {
        switch(opt) {
            case TARGET_OPT:
                check_option_value(optarg, opt);
                m_server = optarg;
                break;
                
            case PORT_OPT:
                check_option_value(optarg, opt);
                m_port = parse_port_number(optarg);
                break;

            case FILE_OPT:
                check_option_value(optarg, opt);
                m_file = optarg;
                break;
            
            case IP_OPT:
                check_option_value(optarg, opt);
                m_ip = parse_ip_version(optarg);
                break;

            case RETRY_OPT:
                check_option_value(optarg, opt);
                m_retry = parse_retry_number(optarg);
                break;

            case TIMEOUT_OPT:
                check_option_value(optarg, opt);
                m_timeout = parse_timeout_number(optarg);
                break;

            case DEBUG_OPT:
                m_debug = true;
                break;

            case VERBOSE_OPT:
                m_verbose = true;
                break;

            case HELP_OPT:
                print_help_message();
                std::exit(0);

            case ':':
                throw OptionException("Missing argument for option -" +
                    std::string(1, static_cast<char>(optopt)));
                break;

            case '?':
            default:
                throw OptionException("Invalid option specified");
        }
    }

    if (optind < argc) {
        throw OptionException("Unexpected option " + std::string(argv[optind]));
    }

    if (m_server.empty()) {
        throw OptionException("Server name or address not specified");
    }

    if (m_file.empty()) {
        throw OptionException("File name not specified");
    }

    Logger::debug_mode = m_debug;
    Logger::verbose_mode = m_verbose;
}

void Options::check_option_value(char *optarg, int optopt) const {
    std::string option(1, static_cast<char>(optopt));

    if (!optarg || optarg[0] == '-') {
        throw OptionException("Argument for -" + option + " unspecified");
    }
}
    
int Options::parse_retry_number(const std::string &retry_str) const {
    try {
        int retry = std::stoi(retry_str);

        if (retry < 0 || retry > 5) {
            throw OptionException("retry must be number in range 0 to 5 ");
        }

        return retry;
    }
    catch (const std::invalid_argument &e) {
        throw OptionException("Invalid or missing retry number specified");
    }
}

int Options::parse_timeout_number(const std::string &timeout_str) const {
    try {
        int timeout = std::stoi(timeout_str);

        if (timeout < 500 || timeout > 5000) {
            throw OptionException("Timeout must be number in range 500 to 5000 ms");
        }

        return timeout;
    }
    catch (const std::invalid_argument &e) {
        throw OptionException("Invalid or missing timeout value specified");
    }
}

uint16_t Options::parse_port_number(const std::string &port_str) const {
    try {
        int port = std::stoi(port_str);

        if (port < MIN_PORT || port > MAX_PORT) {
            throw OptionException("Port out of range " + 
                std::to_string(MIN_PORT) + "-" + std::to_string(MAX_PORT));
        }

        return static_cast<uint16_t>(port);
    }
    catch (const std::invalid_argument &e) {
        throw OptionException("Invalid or missing port specified");
    }
}

uint16_t Options::parse_ip_version(const std::string &ip_str) const {
    try {
        int ip = std::stoi(ip_str);

        if (ip != IP_V4 && ip != IP_V6) {
            throw OptionException("Not supported Internet Protocol" + std::to_string(ip) + ',' + "enter version " +
                std::to_string(IP_V4) + " or " + std::to_string(IP_V6));
        }

        return static_cast<unsigned>(ip);
    }
    catch (const std::invalid_argument &e) {
        throw OptionException("Invalid or missing port specified");
    }
}