/**
 * @file trie.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Trie class source file
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/dns/trie.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/domain_exception.hpp"
#include "../include/exceptions/option_exception.hpp"

static int g_node_counter = 0;

std::regex Trie::domain_regex{
    "^(?:[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?\\.)*[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?$"
};

Trie::Trie(const std::string &filename): m_root(new Node) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        throw OptionException("Failed to open file");
    }

    while (std::getline(file, line)) {
        m_line_counter++;

        if (!line.empty()) {
            if (line.back() == '\r') {
                line.pop_back();
            }
            
            add_domain(line);
        }
    }

    // print_tree(m_root, 0);
    // Logger::debug("Trie node count: " + std::to_string(g_node_counter));
    file.close();
}

void Trie::add_domain(const std::string &domain_name) {
    Node *node = m_root;
    std::vector<std::string> domain_subs;

    if (!parse_domain(domain_name, domain_subs)) {
        Logger::warning("Invalid domain format in file at line " + 
            std::to_string(m_line_counter) + " [skip domain]");
    }

    for (auto it = domain_subs.rbegin(); it != domain_subs.rend(); ++it) {
        auto child = node->children.find(*it);

        if (child != node->children.end()) {
            node = child->second;
        }
        else {
            Node* tmp = new Node();
            node->children.emplace(*it, tmp);
            node = tmp;
        }
    }

    node->blocked = true;
}

bool Trie::parse_domain(const std::string &domain_name, std::vector<std::string> &domain_subs) {
    std::stringstream stream(domain_name);
    std::string sub;

    if (!std::regex_match(domain_name, domain_regex)) {
        return false;
    }

    while (std::getline(stream, sub, '.')) {
        domain_subs.push_back(sub);
    }
    
    return true;
}

bool Trie::is_blocked(const std::string &domain_name) const {
    Node *node = m_root;
    std::vector<std::string> domain_subs;

    if (!parse_domain(domain_name, domain_subs)) {
        throw DomainException("Invalid domain name format specified");
    }

    for (auto it = domain_subs.rbegin(); it != domain_subs.rend(); ++it) {
        auto child = node->children.find(*it);
        
        if (child == node->children.end()) {
            return false;
        }

        node = child->second;

        if (node->blocked) {
            return true;
        }
    }

    return false;
}

Trie::~Trie() {
    clear_domain(m_root);
}

void Trie::clear_domain(Node *node) {
    for (const auto &pair : node->children) {
        clear_domain(pair.second);
    }

    delete node;
}

void Trie::print_tree(Node* node, int level) const {
    g_node_counter++;
    if (!Logger::debug_enabled) return;

    for (const auto& pair : node->children) {
        for (int i = 0; i < level; ++i) {
            std::cout << "  ";
        }

        std::cout << pair.first << ": " << (pair.second->blocked ? "true" : "") << "\n";
        print_tree(pair.second, level + 1);

        if (level == 0) std::cout << "\n";
    }
}
