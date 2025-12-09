#ifndef SAFE_STOI_H
#define SAFE_STOI_H

#include <string>
#include <cstdlib>

int safe_stoi(const std::string& s) {
    try {
        return std::stoi(s);
    } catch (...) {
        return 0;
    }
}

long safe_stol(const std::string& s) {
    try {
        return std::stol(s);
    } catch (...) {
        return 0;
    }
}

#endif
