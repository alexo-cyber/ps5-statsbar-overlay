/*
 * One-line text form of the performance telemetry.
 * Added 2026-11-27. Value formats follow the performance panel by erickdavestech.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "common_fps/telemetry_wire.hpp"

#include <cstddef>
#include <cstdio>

namespace common_fps {

inline constexpr std::size_t kStatsLineSize = 224;
inline constexpr int kHotCelsius = 80;

/* A reading that is not valid is shown as "--". */
inline void format_stats_line(const TelemetryPacket& t, char* out,
                              std::size_t size) {
    char fps[12] = "--", gpu_w[12] = "--", gpu_clk[16] = "--";
    char load[12] = "--", peak[12] = "--", cpu_t[16] = "--", cpu_clk[16] = "--";
    char soc_t[16] = "--", apu_w[12] = "--", ram[32] = "--", fan[12] = "--";

    if (t.valid & kValidFps) {
        if (t.fps < 10.0f)
            std::snprintf(fps, sizeof fps, "%.1f", static_cast<double>(t.fps));
        else
            std::snprintf(fps, sizeof fps, "%d", static_cast<int>(t.fps + 0.5f));
    }
    if (t.valid & kValidGpuPower)
        std::snprintf(gpu_w, sizeof gpu_w, "%d W",
                      static_cast<int>(t.gpu_power_w + 0.5f));
    if (t.valid & kValidGpuClock)
        std::snprintf(gpu_clk, sizeof gpu_clk, "%u MHz",
                      static_cast<unsigned>(t.gpu_clock_mhz));
    if (t.valid & kValidCpuLoad) {
        std::snprintf(load, sizeof load, "%d%%",
                      static_cast<int>(t.cpu_load + 0.5f));
        int busiest = -1;
        for (int i = 0; i < kTelemetryLanes; ++i)
            if (t.lane_load[i] != kLaneUnknown && t.lane_load[i] > busiest)
                busiest = t.lane_load[i];
        if (busiest >= 0)
            std::snprintf(peak, sizeof peak, "%d%%", busiest);
    }
    if (t.valid & kValidCpuTemp)
        std::snprintf(cpu_t, sizeof cpu_t, "%d \xC2\xB0" "C%s", t.cpu_temp_c,
                      t.cpu_temp_c >= kHotCelsius ? " HOT" : "");
    if (t.valid & kValidCpuClock)
        std::snprintf(cpu_clk, sizeof cpu_clk, "%d.%02d GHz",
                      t.cpu_clock_max_mhz / 1000,
                      (t.cpu_clock_max_mhz % 1000) / 10);
    if (t.valid & kValidSocTemp)
        std::snprintf(soc_t, sizeof soc_t, "%d \xC2\xB0" "C", t.soc_temp_c);
    if (t.valid & kValidApuPower)
        std::snprintf(apu_w, sizeof apu_w, "%d W",
                      static_cast<int>(t.apu_power_w + 0.5f));
    if ((t.valid & kValidRam) && t.ram_total_mb > 0)
        std::snprintf(ram, sizeof ram, "%.1f/%.0f GB",
                      static_cast<double>(t.ram_used_mb) / 1024.0,
                      static_cast<double>(t.ram_total_mb) / 1024.0);
    if (t.valid & kValidFan)
        std::snprintf(fan, sizeof fan, "%u%%",
                      (t.fan_duty_raw * 100u + 512u) / 1024u);

    std::snprintf(out, size,
                  "FPS %s | GPU %s %s | CPU %s (max %s) %s %s | "
                  "SoC %s %s | RAM %s | FAN %s",
                  fps, gpu_w, gpu_clk, load, peak, cpu_t, cpu_clk, soc_t, apu_w,
                  ram, fan);
}

} // namespace common_fps
