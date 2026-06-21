#pragma once
#include <cstdlib>
#include <string>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

class Config {
private:
    static std::unordered_map<std::string, std::string>& getEnvMap() {
        static std::unordered_map<std::string, std::string> envMap;
        static bool loaded = false;
        if (!loaded) {
            loaded = true;
            // List of potential paths to look for the .env file
            std::string paths[] = {
                ".env",
                "../.env",
                "../../.env",
                "config/local.env",
                "../config/local.env",
                "../../config/local.env"
            };
            
            std::ifstream file;
            std::string foundPath;
            for (const auto& path : paths) {
                file.open(path);
                if (file.is_open()) {
                    foundPath = path;
                    break;
                }
            }

            if (file.is_open()) {
                std::string line;
                while (std::getline(file, line)) {
                    // Trim leading/trailing whitespace
                    line.erase(0, line.find_first_not_of(" \t\r\n"));
                    line.erase(line.find_last_not_of(" \t\r\n") + 1);

                    // Skip empty lines or comments
                    if (line.empty() || line[0] == '#') {
                        continue;
                    }

                    size_t eqPos = line.find('=');
                    if (eqPos == std::string::npos) {
                        continue;
                    }

                    std::string key = line.substr(0, eqPos);
                    std::string val = line.substr(eqPos + 1);

                    // Trim key
                    key.erase(0, key.find_first_not_of(" \t\r\n"));
                    key.erase(key.find_last_not_of(" \t\r\n") + 1);

                    // Trim val
                    val.erase(0, val.find_first_not_of(" \t\r\n"));
                    val.erase(val.find_last_not_of(" \t\r\n") + 1);

                    // Remove quotes if present
                    if (val.size() >= 2 && 
                        ((val.front() == '"' && val.back() == '"') || 
                         (val.front() == '\'' && val.back() == '\''))) {
                        val = val.substr(1, val.size() - 2);
                    }

                    envMap[key] = val;
                }
                file.close();
                std::cout << "[Config] Loaded environment variables from: " << foundPath << std::endl;
            } else {
                std::cout << "[Config] No .env or config/local.env file found. Falling back entirely to environment variables." << std::endl;
            }
        }
        return envMap;
    }

public:
    static std::string get(const char* key) {
        auto& envMap = getEnvMap();
        auto it = envMap.find(key);
        if (it != envMap.end()) {
            return it->second;
        }
        const char* value = std::getenv(key);
        return value ? value : "";
    }

    static std::string resolvePath(const std::string& filename) {
        std::string paths[] = {
            filename,
            "../" + filename,
            "../../" + filename,
            "config/" + filename,
            "../config/" + filename,
            "../../config/" + filename
        };
        for (const auto& path : paths) {
            std::ifstream file(path);
            if (file.is_open()) {
                return path;
            }
        }
        return "";
    }
};
