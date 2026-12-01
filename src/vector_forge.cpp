
#include "vectorforge/vector_forge.hpp"
#include <fstream>
#include <sstream>
#include <cstdint>
#include <limits>

#include <stdexcept>
#include <utility>
#include <cctype>
#include <cmath>

namespace vectorforge {

// Create a metric based on its name
std::unique_ptr<DistanceMetric>
VectorForge::createMetric(const std::string& metricName) {

    if (metricName == "l2") {
        return std::make_unique<L2Distance>();
    }

    if (metricName == "cosine") {
        return std::make_unique<CosineDistance>();
    }

    if (metricName == "dot") {
        return std::make_unique<DotProductDistance>();
    }

    throw std::invalid_argument("Unknown distance metric");
}


// Constructor
VectorForge::VectorForge(
    std::size_t dimension,
    const std::string& logFilename,
    const std::string& metricName
)
    : logFilename(logFilename),
      store(dimension),
      logger(logFilename),
      metric(createMetric(metricName)),
      searcher(std::make_unique<TopKSearch>()) {
}


// Insert or update

void VectorForge::insert(
    const VectorId& id,
    const Vector& values
) {

    // Validate ID before writing to the log
    if (id.empty()) {
        throw std::invalid_argument(
            "Vector ID cannot be empty"
        );
    }

    for (unsigned char ch : id) {
        if (std::isspace(ch)) {
            throw std::invalid_argument(
                "Vector ID cannot contain whitespace"
            );
        }
    }

    // Validate vector before writing to the log
    if (values.empty() ||
        values.size() != store.getDimension()) {
        throw std::invalid_argument(
            "Invalid vector dimension"
        );
    }

    for (double value : values) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument(
                "Vector coordinates must be finite"
            );
        }
    }

    // Write-ahead logging:
    // Log first, then modify memory
    logger.logInsert(id, values);

    store.upsert(id, values);
}


// Delete
bool VectorForge::erase(const VectorId& id) {

    // Don't log a deletion if the ID doesn't exist
    if (store.find(id) == nullptr) {
        return false;
    }

    // Log before changing memory
    logger.logDelete(id);

    return store.erase(id);
}


// Top-K search
std::vector<SearchResult> VectorForge::search(
    const Vector& query,
    std::size_t k,
    SearchObserver* observer
) const {

    return searcher->search(
        store,
        *metric,
        query,
        k,
        observer
    );
}


// Change metric
void VectorForge::setMetric(const std::string& metricName) {

    // Create the new metric first
    auto newMetric = createMetric(metricName);

    // Replace the old metric
    metric = std::move(newMetric);
}


// Number of stored vectors
std::size_t VectorForge::size() const noexcept {
    return store.size();
}



void VectorForge::recover() {

    std::ifstream input(logFilename);

    if (!input.is_open()) {
        throw std::runtime_error(
            "Could not open event log for recovery"
        );
    }

    // Build a temporary store.
    // The existing store is replaced only after successful replay.
    VectorStore recoveredStore(store.getDimension());

    std::string line;
    std::uint64_t expectedSequence = 1;

    while (std::getline(input, line)) {

        if (line.empty()) {
            throw std::runtime_error(
                "Empty record found in event log"
            );
        }

        std::istringstream parser(line);

        std::uint64_t sequence;
        std::string operation;
        std::string id;

        if (!(parser >> sequence >> operation >> id)) {
            throw std::runtime_error(
                "Invalid event log record"
            );
        }

        // Check that sequence numbers are consecutive
        if (sequence != expectedSequence) {
            throw std::runtime_error(
                "Invalid event sequence"
            );
        }

        if (expectedSequence ==
            std::numeric_limits<std::uint64_t>::max()) {
            throw std::runtime_error(
                "Event sequence number exhausted"
            );
        }

        ++expectedSequence;

        if (operation == "INSERT") {

            std::size_t dimension;

            if (!(parser >> dimension)) {
                throw std::runtime_error(
                    "Invalid INSERT record"
                );
            }

            if (dimension != recoveredStore.getDimension()) {
                throw std::runtime_error(
                    "Logged vector dimension mismatch"
                );
            }

            Vector values(dimension);

            for (double& value : values) {
                if (!(parser >> value)) {
                    throw std::runtime_error(
                        "Incomplete vector in event log"
                    );
                }
            }

            // Reject unexpected extra data
            std::string extra;

            if (parser >> extra) {
                throw std::runtime_error(
                    "Unexpected data in INSERT record"
                );
            }

            recoveredStore.upsert(id, values);
        }

        else if (operation == "DELETE") {

            // Reject unexpected extra data
            std::string extra;

            if (parser >> extra) {
                throw std::runtime_error(
                    "Unexpected data in DELETE record"
                );
            }

            // A valid logged deletion should remove an existing ID
            if (!recoveredStore.erase(id)) {
                throw std::runtime_error(
                    "DELETE refers to a nonexistent vector"
                );
            }
        }

        else {
            throw std::runtime_error(
                "Unknown event operation"
            );
        }
    }

    if (input.bad()) {
        throw std::runtime_error(
            "Error while reading event log"
        );
    }

    // Replace the current store only after successful replay
    store = std::move(recoveredStore);
}

void VectorForge::setSearchAlgorithm(
    std::unique_ptr<SearchAlgorithm> newSearcher
) {
    if (!newSearcher) {
        throw std::invalid_argument(
            "Search algorithm cannot be null"
        );
    }

    searcher = std::move(newSearcher);
}

} // namespace vectorforge
