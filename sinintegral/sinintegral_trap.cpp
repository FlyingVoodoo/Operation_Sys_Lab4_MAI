#include "sinintegral.hpp"
#include <cmath>

float SinIntegral(float A, float B, float e) {
    float sum = 0.0f;
    float x = A;
    while (x < B) {
        float y1 = std::sin(x);
        float y2 = std::sin(x + e);
        sum += (y1 + y2) / 2.0f * e;
        x += e;
    }
    return sum;
}
