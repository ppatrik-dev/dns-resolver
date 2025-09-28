/**
 * @file resolver.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class header file
 */

#ifndef RESOLVER_HPP
#define RESOLVER_HPP

#include "options.hpp"
#include "trie.hpp"
#include <assert.h>

class Resolver {
private:
    const Options m_opts;
    const Trie m_trie;

public:
    Resolver(int argc, char **argv):
        m_opts(Options(argc, argv)), m_trie(Trie(m_opts.get_file())) {}

    void listen();

public:
    const Options& get_options() const {
        return m_opts;
    }

    const Trie& get_trie() const {
        return m_trie;
    }
};

#endif