
#include "vectorforge/distance_metric.hpp"

#include <cmath>
#include <stdexcept>
#include <algorithm>

namespace vectorforge {

// Helper function to validate dimensions
static void validateDimensions(
    const Vector& a,
    const Vector& b
) {
    if (a.size() != b.size()) {
        throw std::invalid_argument(
            "Vector dimensions do not match"
        );
    }
}


// 1. Euclidean distance
double L2Distance::calculate(
    const Vector& a,
    const Vector& b
) const {

    validateDimensions(a, b);

    double sum = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {
        double difference = a[i] - b[i];

        sum += difference * difference;
    }

    return std::sqrt(sum);
}


// 2. Cosine distance
double CosineDistance::calculate(
    const Vector& a,
    const Vector& b
) const {

    validateDimensions(a, b);

    double dot = 0.0;
    double normA = 0.0;
    double normB = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {

        dot += a[i] * b[i];

        normA += a[i] * a[i];

        normB += b[i] * b[i];
    }

    if (normA == 0.0 || normB == 0.0) {
        throw std::invalid_argument(
            "Cosine distance is undefined for zero vectors"
        );
    }

    double similarity = dot / (std::sqrt(normA) * std::sqrt(normB));

    // Protect against floating-point rounding errors
    similarity = std::clamp(similarity, -1.0, 1.0);

    return 1.0 - similarity;
}


// 3. Negative dot product
double DotProductDistance::calculate(
    const Vector& a,
    const Vector& b
) const {

    validateDimensions(a, b);

    double dot = 0.0;

    for (std::size_t i = 0; i < a.size(); i++) {
        dot += a[i] * b[i];
    }

    return -dot;
}

} // namespace vectorforge
