
#include "vectorforge/search.hpp"

#include <algorithm>
#include <stdexcept>
#include<cmath>

namespace vectorforge {

std::vector<SearchResult> TopKSearch::search(
    const VectorStore& store,
    const DistanceMetric& metric,
    const Vector& query,
    std::size_t k,
    SearchObserver* observer
) const {

    // Validate query dimension
    // Validate query dimension
    if (query.empty() || query.size() != store.getDimension()) {
    throw std::invalid_argument(
        "Query dimension mismatch or empty query"
    );
}

    // Validate that all query coordinates are finite
    for (double value : query) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument(
                "Query coordinates must be finite"
            );
        }
    }

    // No results requested
    if (k == 0) {
        return {};
    }

    std::vector<SearchResult> results;

    // Calculate the score for every stored vector
    for (const auto& entry : store.entries()) {

        const VectorId& id = entry.first;
        const Vector& storedVector = entry.second;

        double score = metric.calculate(query, storedVector);

        // Notify observer if one is provided
        if (observer != nullptr) {
            observer->onVisit(id, score);
        }

results.push_back({id, score});
    }

    // Sort by ascending score
    std::sort(
        results.begin(),
        results.end(),
        [](const SearchResult& a, const SearchResult& b) {

            if (a.score != b.score) {
                return a.score < b.score;
            }

            // Use ID to break ties deterministically
            return a.id < b.id;
        }
    );

    // If fewer than k vectors exist, return all of them
    if (results.size() > k) {
        results.resize(k);
    }

    return results;
}

} // namespace vectorforge
