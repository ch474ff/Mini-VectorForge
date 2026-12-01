
#include "vectorforge/vector_store.hpp"
#include <cmath>
#include <stdexcept>
#include <cctype>
namespace vectorforge {

// 1. Constructor
VectorStore::VectorStore(std::size_t dimension)
    : dimension(dimension) {

    if (dimension == 0) {
        throw std::invalid_argument(
            "Vector dimension must be greater than zero"
        );
    }
}


// 2. Validate vector

void VectorStore::validate(const Vector& values) const {

    // Check whether vector is empty
    if (values.empty()) {
        throw std::invalid_argument(
            "Empty vectors are not allowed"
        );
    }

    // Check whether vector has the correct dimension
    if (values.size() != dimension) {
        throw std::invalid_argument(
            "Vector dimension mismatch"
        );
    }

    // Check whether all coordinates are finite
    for (double value : values) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument(
                "Vector coordinates must be finite"
            );
        }
    }
}



// 3. Insert or update a vector

void VectorStore::upsert(
    const VectorId& id,
    const Vector& values
) {

    // IDs cannot be empty
    if (id.empty()) {
        throw std::invalid_argument(
            "Vector ID cannot be empty"
        );
    }

    // IDs cannot contain whitespace
    for (unsigned char ch : id) {
        if (std::isspace(ch)) {
            throw std::invalid_argument(
                "Vector ID cannot contain whitespace"
            );
        }
    }

    // Validate the vector before storing it
    validate(values);

    // Insert if ID is new, otherwise update existing vector
    storage[id] = values;
}



// 4. Delete a vector
bool VectorStore::erase(const VectorId& id) {

    // erase() returns the number of elements removed
    return storage.erase(id) > 0;
}


// 5. Find a vector using its ID
const Vector* VectorStore::find(const VectorId& id) const {

    auto it = storage.find(id);

    // ID does not exist
    if (it == storage.end()) {
        return nullptr;
    }

    // Return pointer to the stored vector
    return &it->second;
}


// 6. Return the number of stored vectors
std::size_t VectorStore::size() const noexcept {
    return storage.size();
}


// 7. Return the configured vector dimension
std::size_t VectorStore::getDimension() const noexcept {
    return dimension;
}


// 8. Return all stored entries (read-only)
const std::unordered_map<VectorId, Vector>&
VectorStore::entries() const noexcept {
    return storage;
}

} // namespace vectorforge
