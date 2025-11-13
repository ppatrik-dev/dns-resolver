/**
 * @file main.cpp
 * @author Patrik Procházka (xprochp00)
 * @brief Main source file
 */

#include <iostream>
#include "../include/dns/resolver.hpp"
#include "../include/logger.hpp"
#include "../include/exceptions/option_exception.hpp"
#include "../include/exceptions/domain_exception.hpp"
#include "../include/exceptions/network_exception.hpp"

int main(int argc, char **argv) {
    try {
        Resolver resolver(argc, argv);
        
        Logger::verbose_mode = resolver.get_verbose_mode();

        resolver.listen();
    }
    catch (const OptionException &e) {
        Logger::error(e.what());
        return EXIT_FAILURE;
    }
    catch (const DomainException &e) {
        Logger::error(e.what());
        return EXIT_FAILURE;
    }
    catch (const NetworkException &e) {
        Logger::error(e.what());
        return EXIT_FAILURE;
    }

    return 0;
}