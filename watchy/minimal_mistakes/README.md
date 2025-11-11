# Minimal Mistakes Watchy Firmware

An opinionated Watchy firmware that renders a crisp, information-dense watch
face inspired by the typography of the Minimal Mistakes Jekyll theme that ships
with this repository.

The watch face highlights the current time, date, battery voltage, and step
count, and it embraces Watchy's deep-sleep first philosophy: there are no
continuous animations or background Wi-Fi tasks unless you explicitly enable
them via `settings`.

## Features

- High-contrast header band with customizable title text.
- Bold time rendering with optional 12-hour or 24-hour modes.
- Two-line date layout: abbreviated weekday/month on the first line, the full
  year on the second.
- Optional battery voltage and pedometer metrics along the bottom edge.
- Lightweight configuration knobs via `include/watchface_config.h`.
- PlatformIO-based project ready to flash onto any Watchy hardware revision.

## Repository Layout

```
watchy/minimal_mistakes/
├── config.h              # declares the global Watchy settings object
├── include/
│   ├── MinimalMistakesWatchFace.h
│   └── watchface_config.h
├── platformio.ini
└── src/
    ├── MinimalMistakesWatchFace.cpp
    ├── config.cpp        # default (blank) settings instance
    └── main.cpp
```

## Getting Started

1. **Install PlatformIO**  
   - VS Code extension: <https://platformio.org/install/ide?install=vscode>  
   - Command line: `pip install platformio`

2. **Fetch dependencies**  
   ```bash
   cd watchy/minimal_mistakes
   pio pkg install
   ```
   PlatformIO automatically downloads the required libraries declared in
   `platformio.ini` (Watchy, Adafruit GFX, and Adafruit BusIO).

3. **Customize `config.h` (optional but recommended)**  
   The project ships with a blank `watchySettings` instance. Update
   `src/config.cpp` to set Wi-Fi credentials, timezone offsets, weather
  /notification preferences, or any other options supported by the Watchy
   library. Follow SQFMI's documentation for the full list of fields:
   <https://watchy.sqfmi.com/docs/firmware/>.

4. **Adjust watch face options**  
   Tweak `include/watchface_config.h` to set 12/24 hour mode, toggle the metrics
   footer, or change the header label without touching the core drawing logic.

5. **Build and upload**  
   Connect your Watchy via USB, flip the power switch to `ON`, then run:
   ```bash
   pio run --target upload
   ```
   To monitor serial logs:
   ```bash
   pio device monitor
   ```

## Customization Tips

- **Fonts**: The watch face uses `FreeSansBold` and `FreeMono` fonts bundled with
  Adafruit GFX. Swap in any other font by including the corresponding header and
  adjusting the font assignments in
  `src/MinimalMistakesWatchFace.cpp::drawTime/Date/Metrics`.
- **Assets**: For bitmap accents, add your bitmaps to `src/` or an `assets/`
  folder and reference them inside `drawHeader`.
- **Weather or notifications**: Extend `drawMetrics` to render weather data or
  custom indicators. The `Watchy` base class exposes Wi-Fi helpers and weather
  caching once the relevant fields in `settings` are populated.

## Testing Without Hardware

While Watchy is hardware-centric, you can still compile the project to validate
syntax before flashing:

```bash
pio run
```

If compilation fails, PlatformIO prints the offending translation unit and
library dependency.

## License

The firmware inherits the MIT license from the root project. See
`../../LICENSE.txt` for details.
