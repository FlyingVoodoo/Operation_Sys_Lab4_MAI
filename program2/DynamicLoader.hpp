#pragma once

#include "sinintegral.hpp"
#include "calcE.hpp"
#include <string>

class DynamicLoader {
public:
    DynamicLoader();
    ~DynamicLoader();

    bool Load(const std::string& path);
    std::string Error() const { return lastErr; }

    float (*SinIntegral)(float, float, float) = nullptr;
    float (*E)(int) = nullptr;

private:
    void* handle_ = nullptr;
    std::string lastErr;
};
