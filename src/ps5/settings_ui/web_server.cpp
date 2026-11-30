/*
 * Settings page served to the console's own browser.
 * Added 2026-11-30.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "web_server.hpp"

#include "common_fps/settings.hpp"
#include "media_icon.hpp"
#include "system.hpp"

#include <arpa/inet.h>
#include <cerrno>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <netinet/in.h>
#include <strings.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#ifndef STATSBAR_SETTINGS_PATH
#define STATSBAR_SETTINGS_PATH "/data/statsbar_settings.txt"
#endif

namespace common_fps::ps5::ui {

std::uint32_t load_settings() {
    char text[64]{};
    FILE* file = std::fopen(STATSBAR_SETTINGS_PATH, "rb");
    if (!file)
        return 0;
    const std::size_t n = std::fread(text, 1, sizeof text - 1, file);
    std::fclose(file);
    text[n] = '\0';
    return parse_settings(text);
}

/* Written to a second file first, so a power cut cannot leave half a file. */
bool save_settings(std::uint32_t hidden) {
    static constexpr char kTemporary[] = STATSBAR_SETTINGS_PATH ".new";
    char text[32];
    const int length = format_settings(hidden, text, sizeof text);
    FILE* file = std::fopen(kTemporary, "wb");
    if (!file)
        return false;
    bool ok = std::fwrite(text, 1, static_cast<std::size_t>(length), file) ==
              static_cast<std::size_t>(length);
    if (std::fclose(file) != 0)
        ok = false;
    return ok && std::rename(kTemporary, STATSBAR_SETTINGS_PATH) == 0;
}

int listen_local(int port) {
    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;

    int one = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<std::uint16_t>(port));
    /* Loopback only: other devices on the network cannot connect. */
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(fd, reinterpret_cast<sockaddr*>(&addr), sizeof addr) != 0 ||
        listen(fd, 8) != 0) {
        const int saved = errno;
        close(fd);
        errno = saved;
        return -1;
    }
    return fd;
}

namespace {

constexpr char kOwnOrigin[] = "http://127.0.0.1:8095";

/* A page built into a fixed buffer; extra text is dropped, never overrun. */
struct Page {
    char text[16384]{};
    std::size_t used = 0;

    void add(const char* fmt, ...) {
        if (used >= sizeof text - 1)
            return;
        va_list ap;
        va_start(ap, fmt);
        const int n = std::vsnprintf(text + used, sizeof text - used, fmt, ap);
        va_end(ap);
        if (n > 0)
            used += static_cast<std::size_t>(n);
        if (used > sizeof text - 1)
            used = sizeof text - 1;
    }
};

void send_all(int fd, const char* data, std::size_t size) {
    while (size > 0) {
        const ssize_t n = send(fd, data, size, 0);
        if (n <= 0)
            return;
        data += n;
        size -= static_cast<std::size_t>(n);
    }
}

void reply(int fd, const char* status, const Page& page) {
    char head[256];
    const int n = std::snprintf(head, sizeof head,
                                "HTTP/1.1 %s\r\n"
                                "Content-Type: text/html; charset=utf-8\r\n"
                                "Content-Length: %zu\r\n"
                                "Cache-Control: no-store\r\n"
                                "Connection: close\r\n\r\n",
                                status, page.used);
    send_all(fd, head, static_cast<std::size_t>(n));
    send_all(fd, page.text, page.used);
}

/* After an action, send the browser back to the settings page. */
void go_home(int fd) {
    static constexpr char head[] = "HTTP/1.1 303 See Other\r\n"
                                   "Location: /\r\n"
                                   "Content-Length: 0\r\n"
                                   "Cache-Control: no-store\r\n"
                                   "Connection: close\r\n\r\n";
    send_all(fd, head, sizeof head - 1);
}

void begin(Page& page) {
    page.used = 0;
    page.add(
        "<!doctype html><meta charset=\"utf-8\">"
        "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
        "<title>Stats Bar</title><style>"
        "body{background:#10141c;color:#fff;font:22px sans-serif;"
        "text-align:center;padding:8px 16px;max-width:900px;margin:auto}"
        "h1{margin:10px 0;font-size:34px}p{margin:10px 0}"
        "form{display:inline}"
        "a,button{display:inline-block;margin:6px;padding:14px 28px;border:0;"
        "border-radius:10px;background:#2b64d8;color:#fff;font:inherit;"
        "text-decoration:none;cursor:pointer}"
        ".grid{display:flex;flex-wrap:wrap;justify-content:center}"
        ".grid form{width:50%%}.grid form:first-child{width:100%%}"
        ".grid button{width:calc(100%% - 12px)}"
        ".grid form:first-child button{width:calc(50%% - 12px)}"
        "button.on{background:#1f8a4c}button.off{background:#474f5e}"
        "a:hover,button:hover,a:focus,button:focus{outline:5px solid #ffd166;"
        "filter:brightness(1.2)}"
        /* Last of the button rules, so it wins over the ON and OFF colours. */
        "a:active,button:active,button.busy{background:#ffd166;color:#10141c}"
        "button.busy{cursor:wait}"
        "ul{columns:4 160px;text-align:left;font-size:18px}"
        ".note{color:#ffd166}.small{font-size:18px;color:#aeb6c4}</style>");
}

void post_button(Page& page, const char* path, const char* label) {
    page.add("<form method=\"post\" action=\"%s\"><button>%s</button></form>",
             path, label);
}

void send_home(int fd, const PageState& state) {
    static Page page;
    begin(page);
    page.add("<h1>Stats Bar</h1><p class=\"small\">Choose what the bar shows. "
             "Changes appear in your game within a second.</p>");
    if (state.hidden & kHideBar)
        page.add("<p class=\"note\">The whole bar is hidden.</p>");
    page.add("<div class=\"grid\">");
    for (const StatsItem& item : kStatsItems) {
        const bool shown = !(state.hidden & item.bit);
        /* The address states the wanted result, so a press that arrives
         * twice does not switch back. */
        page.add("<form method=\"post\" action=\"/set/%s/%s\">"
                 "<button class=\"%s\">%s: <b>%s</b></button></form>",
                 item.key, shown ? "off" : "on", shown ? "on" : "off",
                 item.label, shown ? "ON" : "OFF");
    }
    page.add("</div>");
    post_button(page, "/reset", "Show everything");
    if (state.save_failed)
        page.add("<p class=\"note\">Could not save: these choices will be lost "
                 "after a restart.</p>");
    if (state.icon_message[0])
        page.add("<p class=\"note\">%s</p>", state.icon_message);
    if (icon_requested())
        page.add("<p class=\"small\">Media icon added. "
                 "<a href=\"/icon\">Add it again</a></p>");
    else
        page.add("<a href=\"/icon\">Add Media icon</a>");
    page.add("<p class=\"small\">Stats Bar 1.1</p>");
    reply(fd, "200 OK", page);
}

void send_confirm(int fd, PageState& state) {
    static char list[12000];
    static Page page;
    const int others = list_other_apps(list, sizeof list);

    begin(page);
    page.add("<h1>Add the Media icon?</h1>"
             "<p>This console cannot add just one icon. It has to rescan its "
             "whole app folder, so another folder there that has no icon yet "
             "could get one too.</p><p class=\"note\">If you see an icon you do "
             "not recognize afterwards, do not delete it until you know what it "
             "is. Deleting can remove that app's files.</p>");
    /* Adding takes a moment, so the button says that the press arrived. The
     * form still works if scripts are off. */
    page.add("<form method=\"post\" action=\"/icon/add\" onsubmit=\""
             "var b=this.firstChild;b.className='busy';"
             "b.textContent='Adding the icon, please wait...'\">"
             "<button>Yes, add the icon</button></form>");
    page.add("<a href=\"/\">No, go back</a>");
    if (others < 0)
        page.add("<p>The app folder could not be listed.</p>");
    else
        page.add("<p>Other folders in the app folder: %d</p><ul>%s</ul>",
                 others, list);
    state.icon_confirm_open = true;
    reply(fd, "200 OK", page);
}

void send_message(int fd, const char* status, const char* title) {
    static Page page;
    begin(page);
    page.add("<h1>%s</h1><a href=\"/\">Back to settings</a>", title);
    reply(fd, status, page);
}

/* A page from another website must not be able to press our buttons. */
bool from_our_page(const char* request) {
    const char* line = request;
    while ((line = std::strstr(line, "\r\n")) != nullptr) {
        line += 2;
        if (strncasecmp(line, "Origin:", 7) != 0)
            continue;
        line += 7;
        while (*line == ' ')
            ++line;
        const std::size_t n = sizeof kOwnOrigin - 1;
        if (std::strncmp(line, kOwnOrigin, n) == 0 &&
            (line[n] == '\r' || line[n] == '\0'))
            return true;
        log_line("blocked request from origin: %.60s", line);
        return false;
    }
    return true; /* no Origin header */
}

bool starts_with(const char* text, const char* start) {
    return std::strncmp(text, start, std::strlen(start)) == 0;
}

/* Handles "POST /set/<key>/<on|off> ". */
bool apply_switch(const char* request, PageState& state) {
    for (const StatsItem& item : kStatsItems) {
        for (int show = 0; show <= 1; ++show) {
            char start[40];
            std::snprintf(start, sizeof start, "POST /set/%s/%s ", item.key,
                          show ? "on" : "off");
            if (!starts_with(request, start))
                continue;
            if (show)
                state.hidden &= ~item.bit;
            else
                state.hidden |= item.bit;
            return true;
        }
    }
    return false;
}

} // namespace

void serve_client(int client, PageState& state) {
    /* The browser is on this console, so a request arrives at once. A silent
     * connection must not hold up the overlay for long. */
    timeval receive{0, 300000};
    timeval transmit{1, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &receive, sizeof receive);
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &transmit, sizeof transmit);

    static char request[4096];
    std::size_t used = 0;
    /* Read all the headers; the buttons send no body. */
    for (int reads = 0; reads < 8 && used < sizeof request - 1; ++reads) {
        const ssize_t n =
            recv(client, request + used, sizeof request - 1 - used, 0);
        if (n <= 0)
            return;
        used += static_cast<std::size_t>(n);
        request[used] = '\0';
        if (std::strstr(request, "\r\n\r\n"))
            break;
    }
    if (used == 0)
        return;

    if (starts_with(request, "POST ")) {
        if (!from_our_page(request)) {
            send_message(client, "403 Forbidden",
                         "Blocked: that did not come from this page");
        } else if (apply_switch(request, state) ||
                   starts_with(request, "POST /reset ")) {
            if (starts_with(request, "POST /reset "))
                state.hidden = 0;
            state.save_failed = !save_settings(state.hidden);
            state.icon_message[0] = '\0';
            go_home(client);
        } else if (starts_with(request, "POST /icon/add ")) {
            if (state.icon_confirm_open) {
                state.icon_confirm_open = false;
                add_icon(state.icon_message, sizeof state.icon_message);
            }
            go_home(client);
        } else {
            send_message(client, "404 Not Found", "Not found");
        }
    } else if (starts_with(request, "GET / ") ||
               starts_with(request, "GET /?")) {
        /* "/?..." covers a launcher that appends a query to the address. */
        send_home(client, state);
    } else if (starts_with(request, "GET /icon ")) {
        send_confirm(client, state);
    } else {
        send_message(client, "404 Not Found", "Not found");
    }
}

} // namespace common_fps::ps5::ui
