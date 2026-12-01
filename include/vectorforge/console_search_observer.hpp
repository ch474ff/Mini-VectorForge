
#pragma once

#include "search.hpp"

#include <iostream>
#include <iomanip>

namespace vectorforge {

class ConsoleSearchObserver : public SearchObserver {
public:
    void onVisit(
        const VectorId& id,
        double score
    ) override {

        std::cout << "[VISITED] ID: " << id
                  << " | Score: "
                  << std::setprecision(10)
                  << score << '\n';
    }
};

}
