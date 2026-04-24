#include "DataLoader.h"
#include <fstream>
#include <sstream>
#include <string>

std::vector<int> loadCSV(const std::string& path) {
    std::vector<int> data;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        while (std::getline(ss, token, ',')) {
            try {
                size_t pos;
                int val = std::stoi(token, &pos);
                if (pos == token.size()) data.push_back(val);
            } catch (...) {}
        }
    }
    return data;
}
