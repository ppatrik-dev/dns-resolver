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

/**
 * @class Trie
 * @brief Trie-based structure for storing and querying blocked domain names.
 *
 * The Trie class implements an efficient prefix-based lookup structure used for
 * domain filtering. It supports loading domain names from a file, parsing them
 * into hierarchical labels, and determining whether a requested domain or any
 * of its parent domains is flagged as blocked. The implementation stores the domain 
 * segments in reverse order to allow efficient matching on TLD and subdomain levels.
 */
class Trie {
private:
    /**
     * @brief Internal node used in the trie structure.
     *
     * Each node contains a flag indicating whether the domain represented
     * by the current path is blocked and a map of child nodes keyed by
     * individual domain components (labels).
     */
    struct Node {
        bool blocked = false;
        std::unordered_map<std::string, std::unique_ptr<Node>> children;
    };

    std::unique_ptr<Node> m_root;
    unsigned long m_line_counter = 0;
    static std::regex domain_regex;

public:
    /**
     * @brief Constructs a Trie and loads domain rules from a file.
     *
     * Reads domain entries line-by-line from the specified file and inserts
     * them into the trie structure. Each domain may represent a full domain
     * or a wildcard-style parent domain.
     *
     * @param filename Path to a file containing domain names to block.
     * @throws OptionException If the file cannot be opened or parsed.
     */
    Trie(const std::string &filename);

    /**
     * @brief Checks whether a domain name is blocked.
     *
     * Determines whether the given domain or any of its parent domains
     * exist in the trie and are marked as blocked.
     *
     * @param domain_name Fully qualified domain name
     * @return True if the domain is blocked or inherits blocking from a parent.
     * 
     * @throws DomainException If the question name has invalid format
     */
    bool is_blocked(const std::string &domain_name) const;

    /**
     * @brief Parses a domain name into its hierarchical components.
     *
     * Splits a domain into individual labels reversing 
     * the storage order to match trie layout.
     *
     * @param domain_name Domain string to parse.
     * @param domain_subs Output vector containing extracted components.
     * @return True if parsing was successful, false if input is invalid.
     */
    static bool parse_domain(const std::string &domain_name,
                             std::vector<std::string> &domain_subs);

private:
    /**
     * @brief Inserts a domain into the trie.
     * @param domain_name Domain string to add.
     */
    void add_domain(const std::string &domain_name);

    /**
     * @brief Prints internal trie structure.
     * @param node Starting node.
     * @param level Tree depth for formatting.
     */
    void print_tree(Node* node, int level) const;

    /**
     * @brief Converts domain names to lowercase.
     * @param domain_name Input string.
     * @return Lowercased version.
     */
    static std::string to_lower(const std::string &domain_name) {
        std::string str(domain_name);

        std::transform(str.begin(), str.end(), str.begin(),
            [](unsigned char c){ return std::tolower(c); });

        return str;
    }

    /**
     * @brief Ensures trailing dot notation for consistency.
     * @param domain_name Input domain.
     * @return Domain with trailing dot (if not already present).
     */
    static std::string add_dot(const std::string &domain_name) {
        if (!domain_name.empty() && domain_name.back() != '.')
            return domain_name+ '.';

        return domain_name;
    }
};

#endif