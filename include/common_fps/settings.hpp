/*
 * Which parts of the stats bar are hidden.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace common_fps {

/* Bits of TelemetryPacket::hidden. Zero shows everything. */
inline constexpr std::uint32_t kHideBar = 1u << 0;
inline constexpr std::uint32_t kHideFps = 1u << 1;
inline constexpr std::uint32_t kHideGpu = 1u << 2;
inline constexpr std::uint32_t kHideCpu = 1u << 3;
inline constexpr std::uint32_t kHideSoc = 1u << 4;
inline constexpr std::uint32_t kHideRam = 1u << 5;
inline constexpr std::uint32_t kHideFan = 1u << 6;
inline constexpr std::uint32_t kHideAllBits = 0x7fu;

struct StatsItem {
    std::uint32_t bit;
    const char* key;   /* used in the settings page address */
    const char* label;
};

inline constexpr StatsItem kStatsItems[] = {
    {kHideBar, "bar", "Whole bar"},
    {kHideFps, "fps", "FPS"},
    {kHideGpu, "gpu", "GPU power and clock"},
    {kHideCpu, "cpu", "CPU load, temp, clock"},
    {kHideSoc, "soc", "SoC temp and power"},
    {kHideRam, "ram", "RAM"},
    {kHideFan, "fan", "Fan"},
};

/* The settings file holds one line, "hidden=<number>". Anything else, or an
 * unknown bit, falls back to showing that part. */
inline std::uint32_t parse_settings(const char* text) {
    if (std::strncmp(text, "hidden=", 7) != 0 || text[7] < '0' || text[7] > '9')
        return 0;
    char* end = nullptr;
    const unsigned long value = std::strtoul(text + 7, &end, 10);
    if (*end != '\0' && *end != '\n' && *end != '\r')
        return 0;
    return static_cast<std::uint32_t>(value) & kHideAllBits;
}

inline int format_settings(std::uint32_t hidden, char* out, std::size_t size) {
    return std::snprintf(out, size, "hidden=%u\n",
                         static_cast<unsigned>(hidden & kHideAllBits));
}

} // namespace common_fps
