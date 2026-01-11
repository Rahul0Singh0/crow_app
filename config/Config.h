#pragma once
#include <cstdlib>
#include <string>

class Config {
public:
    static std::string get(const char* key) {
        const char* value = std::getenv(key);
        return value ? value : "";
    }
};
