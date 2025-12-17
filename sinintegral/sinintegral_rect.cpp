#include "sinintegral.hpp"
#include <cmath>

float SinIntegral(float A, float B, float e) {
    float sum = 0.0f;
    float x = A;
    while (x < B) {
        sum += std::sin(x) * e;
        x += e;
    }
    return sum;
}
