# PS5 Stats Bar Overlay

A one-line performance overlay at the top of the screen for a PlayStation 5 running homebrew.

![Stats bar in a game (mockup)](statsbar-preview.png)

    FPS 60 | GPU 120 W 2230 MHz | CPU 45% (max 87%) 62 °C 3.50 GHz | SoC 58 °C 180 W | RAM 9.2/16 GB | FAN 35%

*Example values.*

This is a modified version of
[ps5-hud-dualsense-overlay](https://github.com/erickdavestech/ps5-hud-dualsense-overlay) by
**erickdavestech**, which builds on **Common FPS for PS5** by **porhe911** and **SimpleFPS** by
**khalifa007**. The hard work is theirs: see [CREDITS.md](CREDITS.md).

## What is different

- The performance panel and the controller display are replaced by one line of text.
- CPU per-thread bars are summarised as the busiest thread (`max`).
- `HOT` appears next to the CPU temperature at 80 °C or higher.
- A settings page on the console switches parts of the line on or off (new in 1.1).
- Sensor, injection and hook code is unchanged. Game detection only gained one exception, so the
  Stats Bar app is not treated as a game.

## Version

**1.1** (release `v1.1.0`). Changes are listed in [CHANGELOG.md](CHANGELOG.md).

## Compatibility

| System software | 1.1 | 1.0 |
|---|---|---|
| 12.40 | Bar, settings page and saved choices reported working on one PS5 | Reported working on one PS5 |
| 13.60 | Not tested | Reported working |
| Other versions | Not tested | Not tested |

Adding the Media icon has not been tested on 13.x.

## Usage

**[Download the latest version from the Releases page](../../releases/latest)** (get `statsbar.elf`).

1. Run your homebrew setup as usual. If an older version is running, restart the console first.
2. Load `statsbar.elf` **once** per boot with your payload manager.
3. The settings page opens in the console's browser (after each restart, until you add the Media
   icon).
4. Open a game. The line appears only while a game is running.

Do not run it together with another overlay from this family (the original HUD, Common FPS,
SimpleFPS or ps5-dualsense-overlay).

## Settings

**[How the settings page works, with screenshots](SETTINGS.md)**

![Settings page with GPU and RAM switched off](docs/images/settings-switched-off.png)

*Screenshot taken in a computer browser; it can look different on the console.*

Switch **Whole bar**, **FPS**, **GPU**, **CPU**, **SoC**, **RAM** and **Fan** on or off. Changes
appear in your game within a second and are saved for the next time.

- To open the page again, load `statsbar.elf` a second time, or use the Media icon below.
- The page is served by the console to itself (`127.0.0.1`, port 8095). Other devices on your network
  cannot connect to it.
- The page works only while `statsbar.elf` is running.

### Media icon (optional)

An icon under **Home → Media** opens the settings page. You add it yourself, once:

1. On the settings page choose **Add Media icon**.
2. Read the warning and take a photo of the folder list.
3. Choose **Yes, add the icon**, wait a moment, then look under **Home → Media** for **Stats Bar**.

To add it, the console has to rescan its whole app folder, so another folder there could get an icon
too. Read [Unknown icons](UNINSTALL.md#unknown-icons) first. The bar and settings page work without
the icon.

## Uninstall

See **[UNINSTALL.md](UNINSTALL.md)**: stop the bar, delete the icon and the ELF, remove leftover
files, and what to do if unknown icons appear.

## Notes

- A reading that is not available shows `--`.
- `FAN` is the fan duty as a percentage, not RPM. It stayed at 23% during early use on 12.40;
  whether that is the console's minimum speed or a reading problem is not confirmed.
- Text position and size: `kTextX`, `kTextY` and `kTextSize` in
  `src/ps5/shellui_payload/commonfps_shellui.cpp`.

## Building

See [BUILDING.md](BUILDING.md).

## Disclaimer

Use at your own risk, only on hardware you own. Injecting into the system interface can crash the
console. Modifying a console may void its warranty and break the platform's terms of service, so keep
it offline. Provided without warranty of any kind. Not affiliated with or endorsed by Sony
Interactive Entertainment or AMD.

## License

**GPL-3.0-or-later**, see [LICENSE](LICENSE). The unused controller artwork kept in the source tree is
by Zacksly, CC BY 3.0, see [assets/source/LICENSE.txt](assets/source/LICENSE.txt).
