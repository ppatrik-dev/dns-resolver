/**
 * @file options.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Options class header file
 */

#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <unistd.h>
#include <stdint.h>
#include "../exceptions/option_exception.hpp"

#define TARGET_OPT    's'
#define PORT_OPT      'p'
#define FILE_OPT      'f'
#define IP_OPT        'i'
#define DEBUG_OPT     'd'
#define VERBOSE_OPT   'v'  

#define OPTION_SUCCESS 0
#define OPTION_ERROR   1

#define MIN_PORT       1
#define MAX_PORT   65535

#define IP_V4          4
#define IP_V6          6

class Options {
private:
    std::string m_server;
    uint16_t m_port;
    std::string m_file;
    unsigned int m_ip;
    bool m_debug;
    bool m_verbose;

public:
    Options(int argc, char **argv): 
            m_port(53), m_ip(4), m_debug(false), m_verbose(false) {
                
        parse(argc, argv);
    }

private:
    void parse(int argc, char **argv); 

    uint16_t parse_port_number(const std::string &port_str) const;
    uint16_t parse_ip_version(const std::string &ip_str) const;

    void check_option_value(char *optarg, int optopt) const;

public:
    const std::string& get_server() const {
        return m_server;
    }

    uint16_t get_port() const {
        return m_port;
    }

    const std::string& get_file() const {
        return m_file;
    }

    int get_ip() const {
        return m_ip;
    }

    bool get_debug() const {
        return m_debug;
    }

    bool get_verbose() const {
        return m_verbose;
    }
};

#endif