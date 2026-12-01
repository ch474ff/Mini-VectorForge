
#pragma once

#include "vectorforge/vector_store.hpp"

#include <fstream>
#include <string>
#include <cstdint>

namespace vectorforge {

class EventLogger {
private:
    std::ofstream logFile;

    std::uint64_t nextSequence;

    void writeEvent(const std::string& event);

public:
    explicit EventLogger(const std::string& filename);

    // A logger must not be copied
    EventLogger(const EventLogger&) = delete;

    EventLogger& operator=(const EventLogger&) = delete;

    void logInsert(const VectorId& id, const Vector& values);

    void logDelete(const VectorId& id);

    ~EventLogger() = default;
};

} // namespace vectorforge
