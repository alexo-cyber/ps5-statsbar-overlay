/*
 * Stats bar settings and hidden parts.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "common_fps/stats_line.hpp"

#include <cassert>
#include <cstring>
#include <string>

using namespace common_fps;

static std::string line(std::uint32_t hidden) {
    TelemetryPacket t{};
    t.hidden = hidden;
    char out[kStatsLineSize];
    format_stats_line(t, out, sizeof out);
    return out;
}

int main() {
    assert(line(0) == "FPS -- | GPU -- -- | CPU -- (max --) -- -- | "
                      "SoC -- -- | RAM -- | FAN --");
    assert(line(kHideBar) == " ");
    assert(line(kHideAllBits & ~kHideBar) == " ");
    assert(line(kHideAllBits & ~(kHideBar | kHideFps)) == "FPS --");
    assert(line(kHideAllBits & ~(kHideBar | kHideFan)) == "FAN --");
    assert(line(kHideGpu | kHideCpu | kHideSoc | kHideRam) == "FPS -- | FAN --");

    for (const StatsItem& item : kStatsItems) {
        const std::string text = line(item.bit);
        assert(text.size() < line(0).size());
        assert(text.front() != '|' && text.back() != '|');
        assert(text.find("|  |") == std::string::npos);
    }

    /* A small buffer is cut short, never overrun. */
    char small[12];
    std::memset(small, 'x', sizeof small);
    format_stats_line(TelemetryPacket{}, small, 8);
    assert(std::strlen(small) < 8 && small[8] == 'x');

    char text[32];
    for (std::uint32_t mask = 0; mask <= kHideAllBits; ++mask) {
        format_settings(mask, text, sizeof text);
        assert(parse_settings(text) == mask);
    }
    assert(parse_settings("") == 0);
    assert(parse_settings("hidden=") == 0);
    assert(parse_settings("hidden=abc") == 0);
    assert(parse_settings("hidden=-1") == 0);
    assert(parse_settings("hidden=2x") == 0);
    assert(parse_settings("other=2") == 0);
    assert(parse_settings("hidden=2\r\n") == 2);
    assert(parse_settings("hidden=130") == 2);
    return 0;
}
