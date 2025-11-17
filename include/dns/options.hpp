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

/**
 * @def TARGET_OPT
 * @def PORT_OPT
 * @def FILE_OPT
 * @def IP_OPT
 * @def DEBUG_OPT
 * @def VERBOSE_OPT
 * 
 * @brief Character values for cli options
 */
#define TARGET_OPT    's'
#define PORT_OPT      'p'
#define FILE_OPT      'f'
#define IP_OPT        'i'
#define RETRY_OPT     'r'
#define TIMEOUT_OPT   't'
#define DEBUG_OPT     'd'
#define VERBOSE_OPT   'v'  
#define HELP_OPT      'h'

/**
 * @def OPTION_SUCCESS
 * @def OPTION_ERROR
 * 
 * @brief Option parsing codes
 */
#define OPTION_SUCCESS 0
#define OPTION_ERROR   1

/**
 * @def MIN_PORT
 * @def MAX_PORT
 * 
 * @brief Port number range limits values
 */
#define MIN_PORT       1
#define MAX_PORT   65535

/**
 * @def IP_V4
 * @def IP_V6
 * 
 * @brief IP version codes
 */
#define IP_V4          4
#define IP_V6          6

/**
 * @class Options
 * @brief Handles parsing and storage of command-line configuration options.
 *
 * The Options class is responsible for parsing command-line arguments and
 * setting the resulting configuration values used by the program.
 * Options include server address, port number, filter file, IP version,
 * retry and timeout number, debugging mode, and verbose output setting.
 */
class Options {
private:
    std::string m_server;
    uint16_t m_port;
    std::string m_file;
    unsigned int m_ip;
    uint16_t m_retry;
    uint16_t m_timeout;
    bool m_debug;
    bool m_verbose;

public:
    /**
     * @brief Constructs an Options object and parses command-line arguments.
     *
     * Initializes default values for runtime configuration:
     *   - port = 53
     *   - IPv4 mode
     *   - retry = 1
     *   - timeout = 500
     *   - debug disabled
     *   - verbose disabled
     *
     * After initialization, this constructor calls parse() to process
     * the provided command-line arguments and apply overrides.
     *
     * @param argc Number of command-line arguments.
     * @param argv Array of command-line argument strings.
     *
     * @throws OptionException If invalid or unsupported arguments are encountered.
     */
    Options(int argc, char **argv): 
            m_port(53), m_ip(4), m_retry(1), m_timeout(500), 
            m_debug(false), m_verbose(false) {
    
        parse(argc, argv);
    }

private:
    /**
     * @brief Parses the command-line arguments and updates internal values.
     *
     * Supports extraction and validation of options such as server address,
     * port number, IP version, debug mode, and verbose mode.
     *
     * @param argc Number of command-line arguments.
     * @param argv Array of argument strings.
     *
     * @throws OptionException On missing values or invalid input format.
     */
    void parse(int argc, char **argv);

    /**
     * @brief Validates and converts a port string to a numeric value.
     *
     * @param port_str String containing a port number.
     * @return Parsed port number.
     *
     * @throws OptionException If the string is not a valid numeric port.
     */
    uint16_t parse_port_number(const std::string &port_str) const;

    /**
     * @brief Parses a retry count value from a string.
     *
     * Converts a numeric string to a integer representing
     * the number of retry attempts. Throws OptionException if the value is
     * invalid, negative, non-numeric, or exceeds allowable range.
     *
     * @param retry_str String containing the retry count to parse.
     * @return Parsed retry count as int.
     *
     * @throws OptionException if parsing fails or value is out of range.
     */
    int parse_retry_number(const std::string &retry_str) const;

    /**
     * @brief Parses a timeout duration from a string.
     *
     * Converts a numeric string to a integer representing
     * the timeout duration in milliseconds. Throws OptionException if the
     * value is invalid, negative, non-numeric, or exceeds limits.
     *
     * @param timeout_str String containing the timeout value to parse.
     * @return Parsed timeout duration as int (milliseconds).
     *
     * @throws OptionException if parsing fails or value is out of range.
     */
    int parse_timeout_number(const std::string &timeout_str) const;

    /**
     * @brief Validates and converts an IP version string ("4" or "6").
     *
     * @param ip_str String representing an IP version.
     * @return Parsed value (4 or 6).
     *
     * @throws OptionException If the value is invalid.
     */
    uint16_t parse_ip_version(const std::string &ip_str) const;

    /**
     * @brief Checks for missing argument values for command-line options.
     *
     * @param optarg The argument provided to an option.
     * @param optopt The option character missing its required value.
     *
     * @throws OptionException If required parameter is missing.
     */
    void check_option_value(char *optarg, int optopt) const;

    /**
     * @brief Prints the help message and exits the program with code 0
     */
    void print_help_message() const;

public:
    /** 
     * @return The configured server address. 
     */
    const std::string& get_server() const {
        return m_server;
    }

    /** 
     * @return The configured port number. 
     */
    uint16_t get_port() const {
        return m_port;
    }

    /** 
     * @return Path to an input file, if specified. 
     */
    const std::string& get_file() const {
        return m_file;
    }

    /** 
     * @return IP version (4 for IPv4, 6 for IPv6). 
     */
    int get_ip() const {
        return m_ip;
    }

    int get_retry() const {
        return m_retry;
    }

    int get_timeout() const {
        return m_timeout;
    }

    /** 
     * @return True if debug output is enabled. 
     */
    bool get_debug() const {
        return m_debug;
    }

    /** 
     * @return True if verbose output is enabled. 
     * */
    bool get_verbose() const {
        return m_verbose;
    }
};

#endif