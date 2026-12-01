
#pragma once

#include "vectorforge/vector_store.hpp"
#include "vectorforge/distance_metric.hpp"
#include "vectorforge/search.hpp"
#include "vectorforge/event_logger.hpp"


#include <memory>
#include <string>
#include <vector>
#include <cstddef>

namespace vectorforge {

class VectorForge {
private:
    std::string logFilename;
    VectorStore store;
    EventLogger logger;
    std::unique_ptr<DistanceMetric> metric;
    std::unique_ptr<SearchAlgorithm> searcher;

    // Creates the requested metric
    static std::unique_ptr<DistanceMetric>
    createMetric(const std::string& metricName);

public:
    VectorForge(
        std::size_t dimension,
        const std::string& logFilename,
        const std::string& metricName = "l2"
    );

    // Insert or update a vector
    void insert(const VectorId& id, const Vector& values);

    // Delete a vector
    bool erase(const VectorId& id);

    // Search for the K closest vectors
    std::vector<SearchResult> search(
        const Vector& query,
        std::size_t k,
        SearchObserver* observer = nullptr
    ) const;

    // Change the active metric
    void setMetric(const std::string& metricName);

    std::size_t size() const noexcept;

    // Rebuild the database from the event log
    void recover();

    void setSearchAlgorithm(
    std::unique_ptr<SearchAlgorithm> newSearcher
    );
};

} // namespace vectorforge
