/*
 * Notifications, logging and runtime library lookup for the settings page.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "system.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>

extern "C" {
#include <ps5/kernel.h>
}

#ifndef STATSBAR_LOG_PATH
#define STATSBAR_LOG_PATH "/data/CommonFPS_v1_2_1.log"
#endif

namespace {

struct NotifyRequest {
    char reserved[45];
    char message[3075];
};

} // namespace

extern "C" int sceKernelSendNotificationRequest(int, NotifyRequest*,
                                                std::size_t, int);

namespace common_fps::ps5::ui {
namespace {

void append_log(const char* text) {
    if (FILE* log = std::fopen(STATSBAR_LOG_PATH, "a")) {
        std::fprintf(log, "settings: %s\n", text);
        std::fclose(log);
    }
}

} // namespace

void log_line(const char* fmt, ...) {
    char text[512];
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(text, sizeof text, fmt, ap);
    va_end(ap);
    append_log(text);
}

void notify(const char* fmt, ...) {
    static NotifyRequest request;
    std::memset(&request, 0, sizeof request);
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(request.message, sizeof request.message, fmt, ap);
    va_end(ap);
    append_log(request.message);
    sceKernelSendNotificationRequest(0, &request, sizeof request, 0);
}

bool load_library(const char* name) {
    if (dlopen(name, RTLD_LAZY))
        return true;
    notify("Stats Bar: cannot load %s", name);
    return false;
}

/* The kernel lookup is used because it works on firmware 12.40. */
std::intptr_t find_function(const char* library, const char* name) {
    if (!load_library(library))
        return 0;
    std::uint32_t handle = 0;
    if (kernel_dynlib_handle(-1, library, &handle) != 0) {
        notify("Stats Bar: cannot find %s after loading", library);
        return 0;
    }
    const std::intptr_t address = kernel_dynlib_dlsym(-1, handle, name);
    if (!address)
        notify("Stats Bar: function missing: %s", name);
    return address;
}

} // namespace common_fps::ps5::ui
