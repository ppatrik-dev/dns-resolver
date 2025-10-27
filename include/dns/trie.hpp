/**
 * @file trie.hpp
 * @author Patrik Procházka (xprochp00)
 * @brief Trie class header file
 */

#ifndef TRIE_HPP
#define TRIE_HPP

#include <vector>
#include <string>
#include <regex>
#include <unordered_map>

class Trie {
private:
    struct Node {
        bool blocked = false;
        std::unordered_map<std::string, std::unique_ptr<Node>> children;
    };

    std::unique_ptr<Node> m_root;
    unsigned long m_line_counter = 0;
    static std::regex domain_regex;

public:
    Trie(const std::string &filename);
    bool is_blocked(const std::string &domain_name) const;
    static bool parse_domain(const std::string &domain_name, std::vector<std::string> &domain_subs);

private:
    void add_domain(const std::string &domain_name);
    void clear_domain(Node *node);
    void print_tree(Node* node, int level) const;

    static std::string to_lower(const std::string &domain_name) {
        std::string str(domain_name);

        std::transform(str.begin(), str.end(), str.begin(),
            [](unsigned char c){ return std::tolower(c); });

        return str;
    }
    
    static std::string add_dot(const std::string &domain_name) {
        if (!domain_name.empty() && domain_name.back() != '.')
            return domain_name+ '.';

        return domain_name;
    }


};

#endif