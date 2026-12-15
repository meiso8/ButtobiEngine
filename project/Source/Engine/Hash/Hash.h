#pragma once

#include<cstdint>
#include<string_view>

constexpr uint64_t Hash(std::string_view str) noexcept {
    constexpr uint64_t FNV_OFFSET_BASIS = 14695981039346656037ULL;
    constexpr uint64_t FNV_PRIME = 1099511628211ULL;
    int64_t hash = FNV_OFFSET_BASIS;

    for (char c : str) {
        hash ^= static_cast<uint64_t>(static_cast<unsigned char>(c));
        hash *= FNV_PRIME;
    }
    return hash;
}