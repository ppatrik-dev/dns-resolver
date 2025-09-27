/**
 * @file resolver.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Resolver class source file
 */

#include <iostream>
#include <iomanip>
#include "../include/dns/resolver.hpp"

void TEST(bool result) {
    static int i = 0;
    std::cerr << "TEST " << std::setw(2) << ++i << ": " << (result ? "\033[32mPASS" : "\033[31mFAIL") << "\033[0m\n";
}

void Resolver::listen() {
    // Test "com"
    TEST(m_trie.is_blocked("illegal.com") == true);
    TEST(m_trie.is_blocked("web.com") == false);
    TEST(m_trie.is_blocked("light.web.com") == false);
    TEST(m_trie.is_blocked("dark.web.com") == true);

    // Test "rs"
    TEST(m_trie.is_blocked("rs") == false);
    TEST(m_trie.is_blocked("propaganda.rs") == true);
    TEST(m_trie.is_blocked("news.rs") == false);
    TEST(m_trie.is_blocked("news.satelit.rs") == true);

    // Test "cn"
    TEST(m_trie.is_blocked("cn") == true);
    TEST(m_trie.is_blocked("anything.cn") == true);
    TEST(m_trie.is_blocked("1cn") == true);
    TEST(m_trie.is_blocked("hidden-cn") == true);
}