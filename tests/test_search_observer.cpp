
#include "vectorforge/search.hpp"

#include <cassert>
#include <iostream>
#include <vector>
#include <string>

using namespace vectorforge;

// Custom observer that records visited vectors
class TestObserver : public SearchObserver {
public:
    std::vector<std::string> visitedIDs;
    std::vector<double> visitedScores;

    void onVisit(
        const VectorId& id,
        double score
    ) override {
        visitedIDs.push_back(id);
        visitedScores.push_back(score);
    }
};

int main() {

    VectorStore store(2);

    store.upsert("101", {1.0, 0.0});
    store.upsert("102", {2.0, 0.0});
    store.upsert("103", {3.0, 0.0});

    TopKSearch searcher;
    L2Distance metric;

    TestObserver observer;

    // Search with observer
    auto results = searcher.search(
        store,
        metric,
        {0.0, 0.0},
        2,
        &observer
    );

    // Verify top-K results
    assert(results.size() == 2);
    assert(results[0].id == "101");
    assert(results[1].id == "102");

    // All three vectors must have been observed
    assert(observer.visitedIDs.size() == 3);
    assert(observer.visitedScores.size() == 3);

    // Verify the observed scores
    for (std::size_t i = 0; i < observer.visitedIDs.size(); i++) {
        if (observer.visitedIDs[i] == "101") {
            assert(observer.visitedScores[i] == 1.0);
        }
        else if (observer.visitedIDs[i] == "102") {
            assert(observer.visitedScores[i] == 2.0);
        }
        else if (observer.visitedIDs[i] == "103") {
            assert(observer.visitedScores[i] == 3.0);
        }
        else {
            assert(false);
        }
    }

    // Search without observer must still work
    auto normalResults = searcher.search(
        store,
        metric,
        {0.0, 0.0},
        2
    );

    assert(normalResults.size() == 2);

    std::cout << "All SearchObserver tests passed!\n";

    return 0;
}
