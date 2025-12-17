#include "calcE.hpp"
#include <cmath>

float E(int x) {
    if (x == 0) return 1.0f;
    return std::pow(1.0f + 1.0f / x, x);
}
