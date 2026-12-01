
#include "vectorforge/vector_forge.hpp"

#include <cassert>
#include <iostream>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace vectorforge;

// Verify that corrupted logs are rejected and existing
// in-memory data remains unchanged.
void testFailedRecoveryPreservesStore(
    const std::string& filename,
    const std::string& logContent
) {
    std::remove(filename.c_str());

    // Create a corrupted event log
    {
        std::ofstream output(filename);
        assert(output.is_open());

        output << logContent;
    }

    {
        VectorForge engine(3, filename, "l2");

        // Add valid data to the current in-memory store
        engine.insert("keep", {9.0, 0.0, 0.0});

        assert(engine.size() == 1);

        bool recoveryRejected = false;

        try {
            engine.recover();
        }
        catch (const std::exception&) {
            recoveryRejected = true;
        }

        // Recovery must reject the corrupted log
        assert(recoveryRejected);

        // Existing in-memory data must remain unchanged
        assert(engine.size() == 1);

        auto results = engine.search(
            {0.0, 0.0, 0.0}, 5
        );

        assert(results.size() == 1);
        assert(results[0].id == "keep");
    }

    std::remove(filename.c_str());
}

int main() {

    const std::string filename = "data/recovery_test.log";

    std::remove(filename.c_str());

    // ----------------------------------------
    // Test 1: Successful recovery
    // ----------------------------------------

    {
        VectorForge engine(3, filename, "l2");

        engine.insert("101", {1.0, 0.0, 0.0});
        engine.insert("102", {2.0, 0.0, 0.0});
        engine.insert("103", {3.0, 0.0, 0.0});
        engine.insert("104", {4.0, 0.0, 0.0});
        engine.insert("105", {5.0, 0.0, 0.0});

        assert(engine.size() == 5);

        engine.erase("102");
        engine.erase("104");

        assert(engine.size() == 3);
    }

    {
        VectorForge engine(3, filename, "l2");

        assert(engine.size() == 0);

        engine.recover();

        assert(engine.size() == 3);

        auto results = engine.search(
            {0.0, 0.0, 0.0}, 5
        );

        assert(results.size() == 3);

        assert(results[0].id == "101");
        assert(results[1].id == "103");
        assert(results[2].id == "105");
    }

    std::remove(filename.c_str());

    // ----------------------------------------
    // Test 2: Unknown operation
    // ----------------------------------------

    testFailedRecoveryPreservesStore(
        "data/recovery_unknown.log",
        "1 INVALID 999\n"
    );

    // ----------------------------------------
    // Test 3: Incorrect sequence number
    // ----------------------------------------

    testFailedRecoveryPreservesStore(
        "data/recovery_sequence.log",
        "2 INSERT 999 3 1 2 3\n"
    );

    // ----------------------------------------
    // Test 4: Non-finite coordinate
    // ----------------------------------------

    testFailedRecoveryPreservesStore(
        "data/recovery_nonfinite.log",
        "1 INSERT 999 3 nan 0 0\n"
    );

    // ----------------------------------------
    // Test 5: Empty record
    // ----------------------------------------

    testFailedRecoveryPreservesStore(
        "data/recovery_empty.log",
        "1 INSERT 999 3 1 2 3\n\n"
    );

    std::cout << "All recovery tests passed!\n";

    return 0;
}
