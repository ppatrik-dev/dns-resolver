/**
 * @file options.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Options class header file
 */

#ifndef OPTIONS_HPP
#define OPTIONS_HPP

#include <unistd.h>
#include <string>
#include <stdint.h>
#include <stdint.h>
#include "../exceptions/option_exception.hpp"

#define SERVER_OPT  's'
#define PORT_OPT    'p'
#define FILE_OPT    'f'

#define OPTION_SUCCESS 0
#define OPTION_ERROR   1

#define MIN_PORT        1
#define MAX_PORT    65535

class Options {
private:
    std::string m_server;
    uint16_t m_port;
    std::string m_file;

public:
    Options(int argc, char **argv): m_port(53) {
        parse(argc, argv);
    }

private:
    void parse(int argc, char **argv); 

    uint16_t parse_port_number(const std::string &port_str) const;

    void check_option_value(char *optarg, int optopt) const {
        std::string option(1, static_cast<char>(optopt));

        if (!optarg || optarg[0] == '-') {
            throw OptionException("Argument for -" + option + " unspecified");
        }
    }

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
};

#endif