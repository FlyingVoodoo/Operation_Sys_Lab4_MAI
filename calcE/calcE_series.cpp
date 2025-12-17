#include "calcE.hpp"

float E(int x) {
    float sum = 1.0f;
    float factorial = 1.0f;
    for (int n = 1; n <= x; ++n) {
        factorial *= n;
        sum += 1.0f / factorial;
    }
    return sum;
}
