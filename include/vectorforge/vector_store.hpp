
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstddef>

namespace vectorforge {

using VectorId = std::string;
using Vector = std::vector<double>;

class VectorStore {
private:
    std::size_t dimension;

    std::unordered_map<VectorId, Vector> storage;

    void validate(const Vector& values) const;

public:
    explicit VectorStore(std::size_t dimension);

    void upsert(const VectorId& id, const Vector& values);

    bool erase(const VectorId& id);

    const Vector* find(const VectorId& id) const;

    std::size_t size() const noexcept;

    std::size_t getDimension() const noexcept;

    const std::unordered_map<VectorId, Vector>&
    entries() const noexcept;
};

} // namespace vectorforge
