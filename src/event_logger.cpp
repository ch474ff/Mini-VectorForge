
#include "vectorforge/event_logger.hpp"

#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <limits>

namespace vectorforge {

// 1. Constructor
EventLogger::EventLogger(const std::string& filename)
    : nextSequence(1) {

    // Read the existing log to find the last sequence number
    std::ifstream input(filename);

    if (input.is_open()) {

        std::string line;

        while (std::getline(input, line)) {

            if (line.empty()) {
                continue;
            }

            std::istringstream parser(line);

            std::uint64_t sequence;

            if (!(parser >> sequence)) {
                throw std::runtime_error(
                    "Invalid sequence number in event log"
                );
            }

            if (sequence >= nextSequence) {

                if (sequence == std::numeric_limits<std::uint64_t>::max()) {
                    throw std::overflow_error(
                        "Event sequence number exhausted"
                    );
                }

                nextSequence = sequence + 1;
            }
        }

        if (input.bad()) {
            throw std::runtime_error(
                "Error while reading existing event log"
            );
        }
    }

    // Open in append mode; existing records are preserved
    logFile.open(filename, std::ios::out | std::ios::app);

    if (!logFile.is_open()) {
        throw std::runtime_error(
            "Could not open event log file"
        );
    }
}


// 2. Write and flush an event
void EventLogger::writeEvent(const std::string& event) {

    logFile << event << '\n';

    // Force buffered data to the output stream
    logFile.flush();

    if (!logFile) {
        throw std::runtime_error(
            "Failed to write event to log file"
        );
    }

    // Increment only after successful write and flush
    ++nextSequence;
}


// 3. Log an insertion
void EventLogger::logInsert(
    const VectorId& id,
    const Vector& values
) {

    std::ostringstream event;

    event << nextSequence
          << " INSERT "
          << id
          << " "
          << values.size();

    // Preserve enough precision to reconstruct double values
    event << std::setprecision(
        std::numeric_limits<double>::max_digits10
    );

    for (double value : values) {
        event << " " << value;
    }

    writeEvent(event.str());
}


// 4. Log a deletion
void EventLogger::logDelete(const VectorId& id) {

    std::ostringstream event;

    event << nextSequence
          << " DELETE "
          << id;

    writeEvent(event.str());
}

} // namespace vectorforge
