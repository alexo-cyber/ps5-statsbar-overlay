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
- Sensor, injection, hook and game detection code is unchanged.

## Version

**1.0** (release `v1.0.0`)

## Compatibility

| System software | Status |
|---|---|
| 12.40 | Reported working on one PS5 |
| 13.60 | Reported working |
| Other versions | Not tested with this version |

## Usage

**[Download the latest version from the Releases page](../../releases/latest)** (get `statsbar.elf`).

1. Run your homebrew setup as usual.
2. Load `statsbar.elf` **once** per boot with your payload manager.
3. Open a game. The line appears only while a game is running.

Do not run it together with another overlay from this family (the original HUD, Common FPS,
SimpleFPS or ps5-dualsense-overlay). To update, restart the console first.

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
