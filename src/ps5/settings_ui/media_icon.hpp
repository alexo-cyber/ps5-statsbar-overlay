/*
 * The "Stats Bar" icon in the Media tab.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <cstddef>

namespace common_fps::ps5::ui {

inline constexpr char kTitleId[] = "SBAR00001";

/* True after the console has accepted a request to add the icon. */
bool icon_requested();
/* Writes the other folder names in the app folder as list items and returns
 * how many there are, or -1 if the folder cannot be read. */
int list_other_apps(char* html, std::size_t size);
/* Adds the icon and writes a short result for the page into message. */
void add_icon(char* message, std::size_t size);

} // namespace common_fps::ps5::ui
