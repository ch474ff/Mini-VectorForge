
#include "vectorforge/distance_metric.hpp"

#include <iostream>
#include <cassert>
#include <cmath>


using namespace vectorforge;

int main() {

    Vector a = {1.0, 2.0, 3.0};
    Vector b = {4.0, 5.0, 6.0};

    L2Distance l2;
    CosineDistance cosine;
    DotProductDistance dot;

    double l2Result = l2.calculate(a, b);
    double cosineResult = cosine.calculate(a, b);
    double dotResult = dot.calculate(a, b);

    assert(std::abs(l2Result - std::sqrt(27.0)) < 1e-9);

    assert(std::abs(cosineResult - 0.025368) < 1e-4);

    assert(dotResult == -32.0);

    std::cout << "L2 Distance: " << l2Result << '\n';
    std::cout << "Cosine Distance: " << cosineResult << '\n';
    std::cout << "Negative Dot Product: " << dotResult << '\n';

    std::cout << "All distance metric tests passed!\n";

    return 0;
}
