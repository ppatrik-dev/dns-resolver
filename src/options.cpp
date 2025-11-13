/**
 * @file options.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Options class source file
 */

#include "../include/dns/options.hpp"
#include "../logger.hpp"
#include "../include/exceptions/option_exception.hpp"
#include <iostream>
#include <string>

void Options::parse(int argc, char **argv) {
    if (argc < 5) {
        throw OptionException("Required options not specified");
    }

    int opt = 0;

    while ((opt = getopt(argc, argv, ":s:p:f:i:dv")) != -1) {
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

            case DEBUG_OPT:
                m_debug = true;
                break;

            case VERBOSE_OPT:
                m_verbose = true;
                break;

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