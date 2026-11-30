/*
 * Settings page served to the console's own browser.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <cstdint>

namespace common_fps::ps5::ui {

inline constexpr int kPort = 8095;
inline constexpr char kPageUrl[] = "http://127.0.0.1:8095/";

struct PageState {
    std::uint32_t hidden = 0;
    bool save_failed = false;
    /* Adding the icon needs a fresh visit to the confirmation page. */
    bool icon_confirm_open = false;
    char icon_message[200]{};
};

/* Listens on 127.0.0.1 only. Returns the socket, or -1 with errno set. */
int listen_local(int port);
/* Reads one request from a connected socket and answers it. */
void serve_client(int client, PageState& state);

/* Settings file. A missing or unreadable file shows everything. */
std::uint32_t load_settings();
bool save_settings(std::uint32_t hidden);

} // namespace common_fps::ps5::ui
