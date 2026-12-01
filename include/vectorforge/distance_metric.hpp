
#pragma once

#include "vector_store.hpp"

namespace vectorforge {

class DistanceMetric {
public:

    // Pure virtual function
    virtual double calculate(
        const Vector& a,
        const Vector& b
    ) const = 0;

    // Virtual destructor
    virtual ~DistanceMetric() = default;
};


class L2Distance : public DistanceMetric {
public:
    double calculate(
        const Vector& a,
        const Vector& b
    ) const override;
};


class CosineDistance : public DistanceMetric {
public:
    double calculate(
        const Vector& a,
        const Vector& b
    ) const override;
};


class DotProductDistance : public DistanceMetric {
public:
    double calculate(
        const Vector& a,
        const Vector& b
    ) const override;
};

} // namespace vectorforge
