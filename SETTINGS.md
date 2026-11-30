# Using the settings page

New in version 1.1: choose what the bar shows, on the console, without restarting.

> **About the pictures:** they are screenshots of the 1.1 settings page taken in a computer browser,
> not on a PS5, so text and sizes can look different on the console. The numbered circles were added
> to explain the buttons. The `DEMO` folder names are made up.

## Open the page

- Load `statsbar.elf`. The page opens in the console's browser. It keeps opening after each restart
  until you add the [Media icon](#add-the-media-icon-optional).
- To open it again, load `statsbar.elf` a second time, or open **Home → Media → Stats Bar** if you
  added the icon.
- The page works only while `statsbar.elf` is running.

## The buttons

![Settings page with every part switched on](docs/images/settings-buttons.png)

| | Button | What it does |
|---|---|---|
| 1 | **Whole bar** | Hides or shows the whole line. Stats Bar keeps running while it is hidden |
| 2 | The six switches below it | Hide or show one part of the line each (see the table below) |
| 3 | **Show everything** | Switches all parts back on |
| 4 | **Add Media icon** | Opens a confirmation page. Nothing is added yet |

| Switch | Part of the line |
|---|---|
| **FPS** | `FPS`: frames per second |
| **GPU power and clock** | `GPU`: power in W and clock in MHz |
| **CPU load, temp, clock** | `CPU`: load, busiest thread (`max`), temperature and clock |
| **SoC temp and power** | `SoC`: temperature and power |
| **RAM** | `RAM`: used and total memory |
| **Fan** | `FAN`: fan duty in percent, not RPM |

## Switch parts off

Press a switch to change it. **Green ON** means the part is shown, **grey OFF** means it is hidden.
Here GPU and RAM are off:

![Settings page with GPU and RAM switched off](docs/images/settings-switched-off.png)

The line in your game changes from this (example values):

    FPS 60 | GPU 120 W 2230 MHz | CPU 45% (max 87%) 62 °C 3.50 GHz | SoC 58 °C 180 W | RAM 9.2/16 GB | FAN 35%

to this:

    FPS 60 | CPU 45% (max 87%) 62 °C 3.50 GHz | SoC 58 °C 180 W | FAN 35%

Return to your game to see the result. Your choices are saved and used again after a restart. If the
page says **Could not save**, they last only until the next restart.

## Add the Media icon (optional)

The icon opens this page from **Home → Media**. Choosing **Add Media icon** shows this first:

![Confirmation page with a warning and the list of app folders](docs/images/settings-confirm-icon.png)

| | Item | What to do |
|---|---|---|
| 1 | The warning | Read it. To add the icon, the console rescans its whole app folder |
| 2 | **Yes, add the icon** | Adds the icon. Press it once and wait a moment |
| 3 | **No, go back** | Returns to the settings without changing anything |
| 4 | The folder list | Take a photo of it **before** pressing Yes |

If an icon you do not recognize appears afterwards, **do not delete it yet**: read
[Unknown icons](UNINSTALL.md#unknown-icons).

When the console accepts the request, the settings page says so:

![Settings page after the icon request was accepted](docs/images/settings-icon-added.png)

Now look under **Home → Media** for **Stats Bar**. **Add it again** opens the confirmation page
again. A message starting with **Not added** means the icon was not added; note the text and
[open an issue](https://github.com/alexo-cyber/ps5-statsbar-overlay/issues).

The Media icon has not been tested on firmware 13.x. See
[Compatibility](README.md#compatibility).

## Remove it

See [UNINSTALL.md](UNINSTALL.md).
