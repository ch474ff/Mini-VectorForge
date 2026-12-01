
#include "vectorforge/event_logger.hpp"

#include <cassert>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <type_traits>

using namespace vectorforge;

int main() {

    const std::string filename = "data/test_events.log";

    // Start with a clean test log
    std::remove(filename.c_str());

    // Check that EventLogger cannot be copied
    static_assert(
        !std::is_copy_constructible_v<EventLogger>
    );

    static_assert(
        !std::is_copy_assignable_v<EventLogger>
    );

    // First logger instance
    {
        EventLogger logger(filename);

        logger.logInsert("101", {1.0, 2.0, 3.0});

        logger.logInsert("102", {4.0, 5.0, 6.0});

        logger.logDelete("101");
    }

    // First logger is destroyed here.
    // Its file stream is automatically closed.

    // Create another logger using the same file
    {
        EventLogger logger(filename);

        // Sequence should continue from 4
        logger.logInsert("103", {7.0, 8.0, 9.0});
    }

    // Read the log and verify its contents
    std::ifstream file(filename);

    assert(file.is_open());

    std::vector<std::string> lines;

    std::string line;

    while (std::getline(file, line)) {
        lines.push_back(line);
    }

    assert(lines.size() == 4);

    assert(lines[0] == "1 INSERT 101 3 1 2 3");
    assert(lines[1] == "2 INSERT 102 3 4 5 6");
    assert(lines[2] == "3 DELETE 101");
    assert(lines[3] == "4 INSERT 103 3 7 8 9");

    std::cout << "All EventLogger tests passed!\n";

    return 0;
}
