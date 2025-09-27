/**
 * @file main.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Main source file
 */

#include <iostream>
#include "../include/dns/resolver.hpp"
#include "../include/exceptions/option_exception.hpp"
#include "../include/exceptions/trie_exception.hpp"

int main(int argc, char **argv) {
    
    try {
        Resolver resolver(argc, argv);
        resolver.listen();
    }
    catch (const OptionException &e) {
        std::cerr << "Option Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    catch (const TrieException &e) {
        std::cerr << "Domain Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return 0;
}