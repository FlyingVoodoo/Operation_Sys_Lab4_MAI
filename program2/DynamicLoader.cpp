#include "DynamicLoader.hpp"
#include <iostream>
#include <dlfcn.h>

using LibHandle = void*;

DynamicLoader::DynamicLoader() = default;

DynamicLoader::~DynamicLoader() {
    if (handle_) {
        dlclose(static_cast<LibHandle>(handle_));
        handle_ = nullptr;
    }
    SinIntegral = nullptr;
    E = nullptr;
}

bool DynamicLoader::Load(const std::string& path) {
    if (handle_) {
        dlclose(static_cast<LibHandle>(handle_));
        handle_ = nullptr;
        SinIntegral = nullptr;
        E = nullptr;
    }
    
    dlerror();
    LibHandle h = dlopen(path.c_str(), RTLD_LAZY | RTLD_LOCAL);
    if (!h) {
        const char* err = dlerror();
        lastErr = err ? err : "dlopen вернул nullptr без сообщения";
        return false;
    }
    
    dlerror();
    void* sym1 = dlsym(h, "SinIntegral");
    const char* err1 = dlerror();
    
    dlerror();
    void* sym2 = dlsym(h, "E");
    const char* err2 = dlerror();
    
    if (err1 || err2 || !sym1 || !sym2) {
        std::string msg = "Не удалось найти символы: ";
        if (err1) msg += std::string("SinIntegral: ") + err1 + "; ";
        else if (!sym1) msg += "SinIntegral: не экспортируется; ";
        if (err2) msg += std::string("E: ") + err2 + "; ";
        else if (!sym2) msg += "E: не экспортируется; ";
        lastErr = msg;
        dlclose(h);
        return false;
    }
    
    handle_ = h;
    SinIntegral = reinterpret_cast<float(*)(float, float, float)>(sym1);
    E = reinterpret_cast<float(*)(int)>(sym2);
    lastErr.clear();
    return true;
}
