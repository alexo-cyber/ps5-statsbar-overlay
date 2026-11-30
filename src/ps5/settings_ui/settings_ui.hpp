/*
 * Ties the settings page into the controller loop.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "media_icon.hpp"
#include "web_server.hpp"

#include <cstdint>
#include <cstring>

namespace common_fps::ps5 {

/* The settings app must not be treated as a game. */
inline bool is_settings_title(const char* title_id) {
    return std::strncmp(title_id, ui::kTitleId, sizeof ui::kTitleId - 1) == 0;
}

class SettingsUi {
public:
    enum class Start { Ready, AlreadyRunning, Unavailable };

    /* Opens the port and loads the saved choices. Writes no log. */
    Start start();
    /* Tells the user it is running; opens the page until the icon exists. */
    void announce();
    /* Used when the payload is loaded a second time. */
    void reopen_page();
    /* Waits up to the given time, answering at most one request. */
    void wait(unsigned microseconds);
    std::uint32_t hidden() const { return state_.hidden; }

private:
    void drop_listener();

    int listener_ = -1;
    int start_error_ = 0;
    unsigned accept_failures_ = 0;
    std::uint64_t next_retry_us_ = 0;
    ui::PageState state_{};
};

} // namespace common_fps::ps5
