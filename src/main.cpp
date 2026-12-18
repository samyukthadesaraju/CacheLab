
#include <iostream>
#include <sstream>
#include <string>
#include "cache.hpp"
#include <chrono>

int main() {
    Cache cache(5);

    std::string input;

    std::cout << "========== CacheLab ==========\n";
    std::cout << "In-memory Key-Value Cache\n";
    std::cout << "Capacity: 5\n";
    std::cout << "Type HELP for available commands.\n\n";

    while (true) {
        std::cout << "cache> ";

        if (!std::getline(std::cin, input)) {
            break;
        }

        std::stringstream ss(input);
        std::string command;
        ss >> command;


if (command == "SET") {
    std::string key;
    std::string value;
    std::string option;

    if (!(ss >> key >> value)) {
        std::cout << "Usage: SET <key> <value> [TTL <seconds>]\n";
        continue;
    }

    // Check whether the user supplied an optional TTL.
    if (ss >> option) {
        long long seconds;

        if (option != "TTL" || !(ss >> seconds) || seconds <= 0) {
            std::cout << "Usage: SET <key> <value> [TTL <positive seconds>]\n";
            continue;
        }

        // Reject unexpected extra arguments.
        std::string extra;
        if (ss >> extra) {
            std::cout << "Too many arguments.\n";
            continue;
        }

        cache.set(key, value, std::chrono::seconds(seconds));
        std::cout << "OK (expires in " << seconds << " seconds)\n";
    } else {
        cache.set(key, value);
        std::cout << "OK\n";
    }
}

        else if (command == "GET") {
            std::string key;

            if (!(ss >> key)) {
                std::cout << "Usage: GET <key>\n";
                continue;
            }

            auto result = cache.get(key);

            if (result.has_value()) {
                std::cout << result.value() << '\n';
            } else {
                std::cout << "(nil)\n";
            }
        }
        else if (command == "DELETE") {
            std::string key;

            if (!(ss >> key)) {
                std::cout << "Usage: DELETE <key>\n";
                continue;
            }

            if (cache.erase(key)) {
                std::cout << "OK\n";
            } else {
                std::cout << "(nil)\n";
            }
        }
        else if (command == "SIZE") {
            std::cout << cache.size() << '\n';
        }

        else if (command == "STATS") {
            std::cout << "\nCache Statistics\n";
            std::cout << "-------------------------\n";
            std::cout << "Hits:      " << cache.hits() << '\n';
            std::cout << "Misses:    " << cache.misses() << '\n';
            std::cout << "Evictions: " << cache.evictions() << '\n';
            std::cout << "Size:      " << cache.size() << '\n';
        }
        
        else if (command == "HELP") {
            std::cout << "Available commands:\n";
            std::cout << "SET <key> <value>\n";
            std::cout << "SET <key> <value> [TTL <seconds>]\n";
            std::cout << "GET <key>\n";
            std::cout << "DELETE <key>\n";
            std::cout << "SIZE\n";
            std::cout << "STATS\n";
            std::cout << "HELP\n";
            std::cout << "EXIT\n";
            
        }
        else if (command == "EXIT") {
            std::cout << "Shutting down CacheLab...\n";
            break;
        }
        else if (!command.empty()) {
            std::cout << "Unknown command. Type HELP for commands.\n";
        }
    }

    return 0;
}
