/**
 * @file trie.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Trie class source file
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include "../include/dns/trie.hpp"
#include "../include/exceptions/trie_exception.hpp"

std::regex Trie::domain_regex{R"(^([a-zA-Z0-9]([a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?\.)+([a-zA-Z0-9]{2,})$)"};

Trie::Trie(const std::string &filename): m_root(new Node) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        throw TrieException("Failed to open file");
    }

    while (std::getline(file, line)) {
        if (!line.empty()) {
            if (line.back() == '\r') {
                line.pop_back();
            }
            
            m_line_counter++;
            add_domain(line);
        }
    }

    print(m_root, 0);
    file.close();
}

void Trie::add_domain(const std::string &domain_name) {
    Node *node = m_root;

    auto domains = parse_domain(domain_name);

    for (auto it = domains.rbegin(); it != domains.rend(); ++it) {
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
}

std::vector<std::string> Trie::parse_domain(const std::string &domain_name) {
    std::vector<std::string> sub_domains;
    std::stringstream stream(domain_name);
    std::string sub;

    if (!std::regex_match(domain_name, domain_regex)) {
        throw TrieException("Invalid domain format at line " + std::to_string(m_line_counter));
    }

    while (std::getline(stream, sub, '.')) {
        sub_domains.push_back(sub);
    }
    
    return sub_domains;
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

void Trie::print(Node* node, int level) {
    for (const auto& pair : node->children) {
        for (int i = 0; i < level; ++i) {
            std::cout << "\t";
        }

        std::cout << pair.first << "\n";
        print(pair.second, level + 1);
    }
}