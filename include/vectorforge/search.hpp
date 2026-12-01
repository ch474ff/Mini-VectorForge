
#pragma once

#include "vector_store.hpp"
#include "distance_metric.hpp"

#include <vector>
#include <cstddef>

namespace vectorforge {

struct SearchResult {
    VectorId id;
    double score;
};

// Observer interface
class SearchObserver {
public:
    virtual void onVisit(
        const VectorId& id,
        double score
    ) = 0;

    virtual ~SearchObserver() = default;
};

// Common interface for all search algorithms
class SearchAlgorithm {
public:
    virtual std::vector<SearchResult> search(
        const VectorStore& store,
        const DistanceMetric& metric,
        const Vector& query,
        std::size_t k,
        SearchObserver* observer = nullptr
    ) const = 0;

    virtual ~SearchAlgorithm() = default;
};

// Current search algorithm
class TopKSearch : public SearchAlgorithm {
public:
    std::vector<SearchResult> search(
        const VectorStore& store,
        const DistanceMetric& metric,
        const Vector& query,
        std::size_t k,
        SearchObserver* observer = nullptr
    ) const override;
};

}
