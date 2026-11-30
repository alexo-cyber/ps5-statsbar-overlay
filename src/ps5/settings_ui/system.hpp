/*
 * Notifications, logging and runtime library lookup for the settings page.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <cstdint>

namespace common_fps::ps5::ui {

/* Shows a notification and appends it to the controller log. */
void notify(const char* fmt, ...);
void log_line(const char* fmt, ...);
/* Loads a system library; returns false (and notifies) on failure. */
bool load_library(const char* name);
/* Loads a system library and looks up one function in it; 0 on failure. */
std::intptr_t find_function(const char* library, const char* name);

} // namespace common_fps::ps5::ui
