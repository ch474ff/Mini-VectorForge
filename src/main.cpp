
#include "vectorforge/vector_forge.hpp"
#include "vectorforge/console_search_observer.hpp"
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace vectorforge;

int main() {

    // Application configuration
    const std::size_t DIMENSION = 3;
    const std::string LOG_FILE = "data/events.log";

    try {

        VectorForge engine(
            DIMENSION,
            LOG_FILE,
            "l2"
        );
        ConsoleSearchObserver observer;
        std::cout << "================================\n";
        std::cout << "       MINI VECTOR FORGE        \n";
        std::cout << "================================\n";

        std::cout << "Vector dimension: " << DIMENSION << '\n';
        std::cout << "Default metric: L2\n";

        std::cout << "\nType HELP to see available commands.\n";

        std::string line;

        while (true) {

            std::cout << "\nVectorForge> ";

            if (!std::getline(std::cin, line)) {
                break;
            }

            std::istringstream input(line);

            std::string command;

            if (!(input >> command)) {
                continue;
            }

            // Convert command to uppercase
            for (char& ch : command) {
                ch = static_cast<char>(
                    std::toupper(static_cast<unsigned char>(ch))
                );
            }

            try {

                // INSERT command
                if (command == "INSERT") {

                    std::string id;

                    if (!(input >> id)) {
                        throw std::invalid_argument(
                            "Usage: INSERT <id> <v1> ... <vn>"
                        );
                    }

                    Vector values;
                    double value;

                    while (input >> value) {
                        values.push_back(value);
                    }

                    if (!input.eof()) {
                        throw std::invalid_argument(
                            "Vector coordinates must be valid numbers"
                        );
                    }

                    if (values.size() != DIMENSION) {
                        throw std::invalid_argument(
                            "Incorrect number of coordinates"
                        );
                    }

                    engine.insert(id, values);

                    std::cout << "Vector inserted/updated successfully.\n";
                }

                // DELETE command
                else if (command == "DELETE") {

                    std::string id;

                    if (!(input >> id)) {
                        throw std::invalid_argument(
                            "Usage: DELETE <id>"
                        );
                    }

                    std::string extra;

                    if (input >> extra) {
                        throw std::invalid_argument(
                            "Too many arguments for DELETE"
                        );
                    }

                    if (engine.erase(id)) {
                        std::cout << "Vector deleted successfully.\n";
                    }
                    else {
                        std::cout << "Vector ID not found.\n";
                    }
                }

                // SEARCH command
                else if (command == "SEARCH") {

                    long long requestedK;

                    if (!(input >> requestedK) || requestedK < 0) {
                        throw std::invalid_argument(
                            "Usage: SEARCH <k> <q1> ... <qn>"
                        );
                    }

                    Vector query;
                    double value;

                    while (input >> value) {
                        query.push_back(value);
                    }

                    if (!input.eof()) {
                        throw std::invalid_argument(
                            "Query coordinates must be valid numbers"
                        );
                    }

                    if (query.size() != DIMENSION) {
                        throw std::invalid_argument(
                            "Incorrect query dimension"
                        );
                    }

                    auto results = engine.search(
                        query,
                        static_cast<std::size_t>(requestedK),
                        &observer
                    );

                    std::cout << "\nSearch results:\n";

                    if (results.empty()) {
                        std::cout << "No matching vectors found.\n";
                    }

                    for (const auto& result : results) {

                        std::cout << "ID: " << result.id
                                  << " | Score: "
                                  << std::setprecision(10)
                                  << result.score << '\n';
                    }
                }
                
                // METRIC command
                else if (command == "METRIC") {

                    std::string metricName;

                    if (!(input >> metricName)) {
                        throw std::invalid_argument(
                            "Usage: METRIC <l2|cosine|dot>"
                        );
                    }

                    // Reject additional arguments
                    std::string extra;

                    if (input >> extra) {
                        throw std::invalid_argument(
                            "Too many arguments for METRIC"
                        );
                    }

                    // Convert metric name to lowercase
                    for (char& ch : metricName) {
                        ch = static_cast<char>(
                            std::tolower(
                                static_cast<unsigned char>(ch)
                            )
                        );
                    }

                    engine.setMetric(metricName);

                    std::cout << "Distance metric changed to: "
                              << metricName << '\n';
                }

                // RECOVER command
                else if (command == "RECOVER") {

                    std::string extra;

                    if (input >> extra) {
                        throw std::invalid_argument(
                            "RECOVER takes no arguments"
                        );
                    }

                    engine.recover();

                    std::cout << "Database recovered successfully.\n";
                    std::cout << "Total vectors: "
                              << engine.size() << '\n';
                }

                // HELP command
                else if (command == "HELP") {

                    std::cout << "\nAvailable commands:\n";

                    std::cout << "INSERT <id> <v1> ... <vn>\n";
                    std::cout << "DELETE <id>\n";
                    std::cout << "SEARCH <k> <q1> ... <qn>\n";
                    std::cout << "METRIC <l2|cosine|dot>\n";
                    std::cout << "RECOVER\n";
                    std::cout << "HELP\n";
                    std::cout << "QUIT\n";
                }

                // QUIT command
                else if (command == "QUIT") {

                    std::cout << "Exiting VectorForge...\n";
                    break;
                }

                else {

                    std::cout << "Unknown command. Type HELP.\n";
                }

            }
            catch (const std::exception& error) {

                std::cout << "Error: " << error.what() << '\n';
            }
        }

    }
    catch (const std::exception& error) {

        std::cerr << "Fatal error: " << error.what() << '\n';

        return 1;
    }

    return 0;
}
