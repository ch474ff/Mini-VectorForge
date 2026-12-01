
#include "vectorforge/vector_store.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <limits>

using namespace vectorforge;

int main() {

    VectorStore store(3);

    // Insert
    store.upsert("101", {1.0, 2.0, 3.0});
    store.upsert("102", {4.0, 5.0, 6.0});

    assert(store.size() == 2);

    // Retrieve
    const Vector* result = store.find("101");

    assert(result != nullptr);
    assert((*result)[0] == 1.0);
    assert((*result)[1] == 2.0);
    assert((*result)[2] == 3.0);

    // Update
    store.upsert("101", {7.0, 8.0, 9.0});

    result = store.find("101");

    assert((*result)[0] == 7.0);

    // Delete
    assert(store.erase("102"));
    assert(store.size() == 1);

    // Nonexistent ID
    assert(!store.erase("999"));

    // Invalid dimension
    bool exceptionThrown = false;

    try {
        store.upsert("103", {1.0, 2.0});
    }
    catch (const std::invalid_argument&) {
        exceptionThrown = true;
    }

    assert(exceptionThrown);

    // Reject NaN
bool nanRejected = false;

try {
    store.upsert("nan", {1.0, NAN, 3.0});
}
catch (const std::invalid_argument&) {
    nanRejected = true;
}

assert(nanRejected);

// Reject infinity
bool infinityRejected = false;

try {
    store.upsert("inf", {1.0, INFINITY, 3.0});
}
catch (const std::invalid_argument&) {
    infinityRejected = true;
}

// Reject ID containing a space
bool spaceRejected = false;

try {
    store.upsert("vector 101", {1.0, 2.0});
}
catch (const std::invalid_argument&) {
    spaceRejected = true;
}

assert(spaceRejected);

// Reject ID containing a tab
bool tabRejected = false;

try {
    store.upsert("vector\t101", {1.0, 2.0});
}
catch (const std::invalid_argument&) {
    tabRejected = true;
}

assert(tabRejected);

assert(infinityRejected);

    std::cout << "All VectorStore tests passed!\n";

    return 0;
}
