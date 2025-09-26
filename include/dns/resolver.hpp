/**
 * @file resolver.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class header file
 */

#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include "options.hpp"

class Resolver {
private:
    const Options m_opts;

public:
    Resolver(int argc, char **argv):
        m_opts(Options(argc, argv)) {}

    void listen() {}

};

#endif