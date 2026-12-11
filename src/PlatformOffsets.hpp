#pragma once

#include <cstdint>
#include <Geode/platform/platform.hpp>

// Offsets verified against Geometry Dash 2.2091 binaries:
// Windows x64: GeometryDash.exe
// Android ARM64: libcocos2dcpp.so
#ifdef GEODE_IS_WINDOWS
    constexpr bool IS_SUPPORTED_PLATFORM = true;
    constexpr std::uintptr_t BASE_URL_OFFSET = 0x757FB8;
    constexpr std::uintptr_t SECONDARY_URL_OFFSET = 0x7580B0;
#elif defined(GEODE_IS_ANDROID64)
    constexpr bool IS_SUPPORTED_PLATFORM = true;
    constexpr std::uintptr_t BASE_URL_OFFSET = 0x1149938;
    constexpr std::uintptr_t SECONDARY_URL_OFFSET = 0x1147CF8;
#else
    constexpr bool IS_SUPPORTED_PLATFORM = false;
    constexpr std::uintptr_t BASE_URL_OFFSET = 0;
    constexpr std::uintptr_t SECONDARY_URL_OFFSET = 0;
#endif

// Amazon builds have different binaries and are intentionally unsupported.
inline bool evaluateAmazon() {
    return false;
}
