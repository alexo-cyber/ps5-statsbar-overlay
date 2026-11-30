/*
 * Ties the settings page into the controller loop.
 * Browser launch follows the ps5-payload-dev SDK "browser" sample.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "settings_ui.hpp"
#include "system.hpp"

#include <cerrno>
#include <ctime>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

namespace common_fps::ps5 {
namespace {

constexpr std::uint64_t kReopenIntervalUs = 5'000'000ULL;

std::uint64_t clock_us() {
    timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<std::uint64_t>(ts.tv_sec) * 1'000'000ULL +
           static_cast<std::uint64_t>(ts.tv_nsec) / 1000ULL;
}

void open_browser() {
    auto user_init = reinterpret_cast<int (*)(void*)>(ui::find_function(
        "libSceUserService.sprx", "sceUserServiceInitialize"));
    auto launch = reinterpret_cast<int (*)(const char*, void*)>(
        ui::find_function("libSceSystemService.sprx",
                          "sceSystemServiceLaunchWebBrowser"));
    if (!user_init || !launch)
        return;
    /* Returns an error if it is already initialized, which is harmless. */
    user_init(nullptr);
    const int rc = launch(ui::kPageUrl, nullptr);
    if (rc != 0)
        ui::notify("Stats Bar: browser did not open, code 0x%08X",
                   static_cast<unsigned>(rc));
}

} // namespace

SettingsUi::Start SettingsUi::start() {
    listener_ = ui::listen_local(ui::kPort);
    if (listener_ < 0) {
        start_error_ = errno;
        if (start_error_ == EADDRINUSE)
            return Start::AlreadyRunning;
    }
    state_.hidden = ui::load_settings();
    return listener_ >= 0 ? Start::Ready : Start::Unavailable;
}

void SettingsUi::announce() {
    if (listener_ < 0) {
        ui::notify("Stats Bar 1.1 is running, but the settings page could not "
                   "start (errno %d)",
                   start_error_);
    } else if (ui::icon_requested()) {
        ui::notify("Stats Bar 1.1 is running. Settings: Home > Media > Stats Bar");
    } else {
        ui::notify("Stats Bar 1.1 is running. Opening settings...");
        open_browser();
    }
}

void SettingsUi::reopen_page() {
    ui::notify("Stats Bar is already running. Opening settings...");
    open_browser();
}

void SettingsUi::drop_listener() {
    if (listener_ >= 0)
        close(listener_);
    listener_ = -1;
    accept_failures_ = 0;
    next_retry_us_ = clock_us() + kReopenIntervalUs;
}

void SettingsUi::wait(unsigned microseconds) {
    if (listener_ < 0) {
        /* Rest mode can break the socket; keep trying to bring it back. */
        if (clock_us() >= next_retry_us_) {
            listener_ = ui::listen_local(ui::kPort);
            next_retry_us_ = clock_us() + kReopenIntervalUs;
        }
        usleep(microseconds);
        return;
    }

    pollfd watch{listener_, POLLIN, 0};
    const int ready = poll(&watch, 1, static_cast<int>(microseconds / 1000U));
    if (ready == 0)
        return;
    if (ready < 0) {
        usleep(microseconds);
        return;
    }
    if (watch.revents & (POLLERR | POLLHUP | POLLNVAL)) {
        drop_listener();
        usleep(microseconds);
        return;
    }
    const int client = accept(listener_, nullptr, nullptr);
    if (client < 0) {
        if (++accept_failures_ >= 5)
            drop_listener();
        usleep(microseconds);
        return;
    }
    accept_failures_ = 0;
    ui::serve_client(client, state_);
    close(client);
}

} // namespace common_fps::ps5
