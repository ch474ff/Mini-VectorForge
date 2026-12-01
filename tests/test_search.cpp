
#include "vectorforge/search.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <limits>

using namespace vectorforge;

int main() {

    VectorStore store(2);

    // Insert 20 vectors
    for (int i = 1; i <= 20; i++) {
        store.upsert(
            "v" + std::to_string(i),
            {static_cast<double>(i), 0.0}
        );
    }

    TopKSearch searcher;
    L2Distance l2;

    Vector query = {0.0, 0.0};

    // Test Top-3
    auto top3 = searcher.search(store, l2, query, 3);

    assert(top3.size() == 3);
    assert(top3[0].id == "v1");
    assert(top3[1].id == "v2");
    assert(top3[2].id == "v3");

    // Test Top-5
    auto top5 = searcher.search(store, l2, query, 5);

    assert(top5.size() == 5);
    assert(top5[0].id == "v1");
    assert(top5[4].id == "v5");

    // Test k = 0
    auto zeroResults = searcher.search(store, l2, query, 0);
    assert(zeroResults.empty());

    // Test k > number of stored vectors
    auto allResults = searcher.search(store, l2, query, 100);
    assert(allResults.size() == 20);

    // Test empty store
    VectorStore emptyStore(2);

    auto emptyResults = searcher.search(
        emptyStore, l2, query, 5
    );
    assert(emptyResults.empty());

    // Test dimension mismatch
    bool exceptionThrown = false;

    try {
        searcher.search(store, l2, {1.0, 2.0, 3.0}, 3);
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // Test NaN query rejection
    bool nanRejected = false;

    try {
        searcher.search(
            store, l2,
            {1.0, std::numeric_limits<double>::quiet_NaN()},
            2
        );
    }
    catch (const std::invalid_argument&) {
        nanRejected = true;
    }

    assert(nanRejected);

    // Test positive infinity query rejection
    bool infinityRejected = false;

    try {
        searcher.search(
            store, l2,
            {1.0, std::numeric_limits<double>::infinity()},
            2
        );
    }
    catch (const std::invalid_argument&) {
        infinityRejected = true;
    }

    assert(infinityRejected);

    std::cout << "All Top-K search tests passed!\n";

    return 0;
}
