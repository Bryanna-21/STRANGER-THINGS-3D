// Platform-neutral campaign save: ASCII text with LF line endings and a checksum,
// so every platform writes identical bytes.
#pragma once
#include <cstdint>
#include <string>
#include "OutpostPuzzle.h"

namespace outpost {

constexpr int SaveVersion = 1;

inline uint32_t checksum(const std::string& s) { // FNV-1a
    uint32_t h = 2166136261u;
    for (unsigned char c : s) { h ^= c; h *= 16777619u; }
    return h;
}

inline std::string writeSave(uint32_t flags) {
    const std::string body = "RSAVE " + std::to_string(SaveVersion) + "\nflags=" + std::to_string(flags) + "\n";
    return body + "check=" + std::to_string(checksum(body)) + "\n";
}

// Returns false, leaving flags untouched, for damaged, unknown or impossible saves.
inline bool readSave(const std::string& text, uint32_t& flags) {
    for (uint32_t candidate : {0u, uint32_t(RootsCut), uint32_t(RootsCut | SluiceOpen)})
        if (text == writeSave(candidate)) { flags = candidate; return true; }
    return false;
}

} // namespace outpost
