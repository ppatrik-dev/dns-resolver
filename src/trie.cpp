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
static size_t g_tree_size = 0;

std::regex Trie::domain_regex{
    "^(?:[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?\\.)*[A-Za-z0-9](?:[A-Za-z0-9-]*[A-Za-z0-9])?$"
};

Trie::Trie(const std::string &filename): m_root(std::make_unique<Node>()) {
    g_node_counter++;
    g_tree_size += (sizeof(std::unique_ptr<Node>) + sizeof(Node));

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

    Logger::info("Trie node count: " + std::to_string(g_node_counter));
    Logger::info("Trie tree size: " + std::to_string(g_tree_size));

    file.close();
}

void Trie::add_domain(const std::string &domain_name) {
    Node *node = m_root.get();
    std::vector<std::string> domain_subs;

    if (!parse_domain(domain_name, domain_subs)) {
        Logger::warning("Invalid domain name format '" + domain_name + "' file at line " + 
            std::to_string(m_line_counter) + " [skip domain]");
    }

    for (auto sub_it = domain_subs.rbegin(); sub_it != domain_subs.rend(); ++sub_it) {
        auto child = node->children.find(*sub_it);

        if (child != node->children.end()) {
            node = child->second.get();
        }
        else {
            node->children.emplace(*sub_it, std::make_unique<Node>());
            node = node->children.at(*sub_it).get();

            g_node_counter++;
            g_tree_size += (sizeof(std::string) + sizeof(std::unique_ptr<Node>) + sizeof(Node));
        }
    }

    node->blocked = true;
}

bool Trie::parse_domain(const std::string &domain_name, std::vector<std::string> &domain_subs) {
    std::stringstream stream(to_lower(domain_name));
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
    Node *node = m_root.get();
    std::vector<std::string> domain_subs;

    if (!parse_domain(domain_name, domain_subs)) {
        throw DomainException("Invalid format in domain name '" + domain_name + "'");
    }

    for (auto sub_it = domain_subs.rbegin(); sub_it != domain_subs.rend(); ++sub_it) {
        auto child = node->children.find(*sub_it);
        
        if (child == node->children.end()) {
            return false;
        }

        node = child->second.get();

        if (node->blocked) {
            return true;
        }
    }

    return false;
}

std::string Trie::to_lower(const std::string &domain_name) {
    std::string str(domain_name);

    std::transform(str.begin(), str.end(), str.begin(),
        [](unsigned char c){ return std::tolower(c); });

    return str;
}

void Trie::print_tree(Node* node, int level) const {
    g_node_counter++;
    if (!Logger::debug_enabled) return;

    for (const auto& pair : node->children) {
        for (int i = 0; i < level; ++i) {
            std::cout << "  ";
        }

        std::cout << pair.first << ": " << (pair.second->blocked ? "true" : "") << "\n";
        print_tree(pair.second.get(), level + 1);

        if (level == 0) std::cout << "\n";
    }
}
