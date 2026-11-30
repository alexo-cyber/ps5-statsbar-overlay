/*
 * The "Stats Bar" icon in the Media tab.
 * Adapted from ps5-browser-app by kvnhrt (GPL-3.0),
 * https://github.com/kvnhrt/ps5-browser-app
 * The "install all" call follows that project and ps5-web-file-manager by
 * owendswang, https://github.com/owendswang/ps5-web-file-manager
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "media_icon.hpp"
#include "system.hpp"

#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef STATSBAR_APP_ROOT
#define STATSBAR_APP_ROOT "/user/app"
#endif
#define APP_DIR STATSBAR_APP_ROOT "/SBAR00001"
#define MARKER APP_DIR "/requested"

extern const std::uint8_t statsbar_param_json[];
extern const std::size_t statsbar_param_json_size;
extern const std::uint8_t statsbar_icon_png[];
extern const std::size_t statsbar_icon_png_size;

namespace common_fps::ps5::ui {
namespace {

bool write_file(const char* path, const void* data, std::size_t size) {
    FILE* file = std::fopen(path, "wb");
    if (!file)
        return false;
    bool ok = std::fwrite(data, 1, size, file) == size;
    if (std::fclose(file) != 0)
        ok = false;
    return ok;
}

bool make_dir(const char* path) {
    return mkdir(path, 0755) == 0 || errno == EEXIST;
}

} // namespace

bool icon_requested() { return access(MARKER, F_OK) == 0; }

int list_other_apps(char* html, std::size_t size) {
    DIR* dir = opendir(STATSBAR_APP_ROOT);
    if (!dir)
        return -1;

    int count = 0;
    std::size_t used = 0;
    html[0] = '\0';
    while (const dirent* entry = readdir(dir)) {
        const char* name = entry->d_name;
        if (name[0] == '.' || std::strcmp(name, kTitleId) == 0)
            continue;
        ++count;

        /* Keep only characters that are safe to place in the page. */
        char safe[64];
        std::size_t n = 0;
        for (; name[n] && n < sizeof safe - 1; ++n) {
            const char c = name[n];
            safe[n] = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                              (c >= '0' && c <= '9') || c == '-' || c == '_' ||
                              c == '.' || c == ' '
                          ? c
                          : '?';
        }
        safe[n] = '\0';
        /* Leave room for a whole item; the count still includes the rest. */
        if (used + n + 16 < size)
            used += static_cast<std::size_t>(
                std::snprintf(html + used, size - used, "<li>%s</li>", safe));
    }
    closedir(dir);
    return count;
}

void add_icon(char* message, std::size_t size) {
    /* Libraries and order from the SDK's install_app sample. They are loaded
     * only here, so the overlay does not depend on them. */
    static constexpr char kInstaller[] = "libSceAppInstUtil.sprx";
    int (*init)() = nullptr;
    int (*terminate)() = nullptr;
    int (*install_all)(void*) = nullptr;

    if (load_library("libSceIpmi.sprx")) {
        init = reinterpret_cast<int (*)()>(
            find_function(kInstaller, "sceAppInstUtilInitialize"));
        terminate = reinterpret_cast<int (*)()>(
            find_function(kInstaller, "sceAppInstUtilTerminate"));
        install_all = reinterpret_cast<int (*)(void*)>(
            find_function(kInstaller, "sceAppInstUtilAppInstallAll"));
    }
    if (!init || !terminate || !install_all) {
        std::snprintf(message, size,
                      "Not added: the installer could not be loaded.");
        return;
    }

    unlink(MARKER);
    if (!make_dir(APP_DIR) || !make_dir(APP_DIR "/sce_sys") ||
        !write_file(APP_DIR "/sce_sys/param.json", statsbar_param_json,
                    statsbar_param_json_size) ||
        !write_file(APP_DIR "/sce_sys/icon0.png", statsbar_icon_png,
                    statsbar_icon_png_size)) {
        const int error = errno;
        notify("Stats Bar: cannot write icon files (errno %d)", error);
        std::snprintf(message, size, "Not added: cannot write files (error %d).",
                      error);
        return;
    }

    /* Left initialized after success, in case the console is still working. */
    static bool initialized = false;
    if (!initialized) {
        const int rc = init();
        if (rc != 0) {
            notify("Stats Bar: installer error 0x%08X",
                   static_cast<unsigned>(rc));
            std::snprintf(message, size, "Not added: installer error 0x%08X.",
                          static_cast<unsigned>(rc));
            return;
        }
        initialized = true;
    }

    const int rc = install_all(nullptr);
    if (rc != 0) {
        notify("Stats Bar: adding the icon failed 0x%08X",
               static_cast<unsigned>(rc));
        std::snprintf(message, size,
                      "Not added: the console returned 0x%08X.",
                      static_cast<unsigned>(rc));
        return;
    }

    if (!write_file(MARKER, "1", 1))
        log_line("could not save the icon marker");
    notify("Stats Bar: the console accepted the icon request");
    std::snprintf(message, size,
                  "The console accepted the request. Wait a moment, then look "
                  "under Home &gt; Media.");
}

} // namespace common_fps::ps5::ui
