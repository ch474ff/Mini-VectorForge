
#include "vectorforge/vector_forge.hpp"

#include <cassert>
#include <iostream>
#include <cstdio>
#include <stdexcept>

using namespace vectorforge;

int main() {

    const std::string filename = "data/engine_test.log";

    std::remove(filename.c_str());

    VectorForge engine(3, filename, "l2");

    // Insert vectors
    engine.insert("101", {1.0, 2.0, 3.0});
    engine.insert("102", {2.0, 3.0, 4.0});
    engine.insert("103", {5.0, 5.0, 5.0});

    assert(engine.size() == 3);

    // Search using L2
    auto results = engine.search({1.0, 2.0, 3.0}, 2);

    assert(results.size() == 2);
    assert(results[0].id == "101");
    assert(results[1].id == "102");

    // Switch to cosine
    engine.setMetric("cosine");

    results = engine.search({1.0, 2.0, 3.0}, 2);

    assert(results.size() == 2);

    // Switch to dot product
    engine.setMetric("dot");

    results = engine.search({1.0, 2.0, 3.0}, 2);

    assert(results.size() == 2);

    // Update an existing vector
    engine.insert("101", {10.0, 10.0, 10.0});

    // Switch back to L2 and check the updated vector
    engine.setMetric("l2");

    results = engine.search({1.0, 2.0, 3.0}, 1);

    assert(results.size() == 1);
    assert(results[0].id == "102");

    // Delete
    assert(engine.erase("103"));
    assert(engine.size() == 2);

    // Nonexistent deletion
    assert(!engine.erase("999"));

    // Invalid metric
    bool exceptionThrown = false;

    try {
        engine.setMetric("invalid");
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }
    bool invalidIdRejected = false;

    try {
        engine.insert("invalid id", {1.0, 2.0, 3.0});
    }
    catch (const std::invalid_argument&) {
        invalidIdRejected = true;
    }

    assert(invalidIdRejected);
    assert(exceptionThrown);

    std::cout << "All VectorForge engine tests passed!\n";

    return 0;
}
