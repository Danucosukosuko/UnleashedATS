# Development

```{include} ../../CONTRIBUTING.md
```

## Video tutorial

A short video tutorial on how to build a custom firmware version ([YouTube mirror](https://youtu.be/WrPj2_DdfjI)):

<iframe width="720" height="405" src="https://rutube.ru/play/embed/1ff6fc7246260b3d404acebd0435d785?p=faQjyf7QWhT3bff2GDrReQ" frameBorder="0" allow="clipboard-write; autoplay" webkitAllowFullScreen mozallowfullscreen allowFullScreen></iframe>

## Compiling the source code

1. Install [Arduino CLI](https://arduino.github.io/arduino-cli/1.2/installation/).
2. Go to the repository root folder
3. Compile and flash the firmware

```shell
arduino-cli compile --jobs 8 -e -p COM_PORT -u ats-mini
```

Build profiles are defined in `ats-mini/sketch.yaml`. Choose the profile matching your receiver's PSRAM with `--profile`: `esp32s3-ospi` for Octal PSRAM or `esp32s3-qspi` for Quad PSRAM. Without this option, Arduino CLI uses `esp32s3-ospi`.

To compile without flashing:

```shell
arduino-cli compile --jobs 8 --profile esp32s3-ospi ats-mini
arduino-cli compile --jobs 8 --profile esp32s3-qspi ats-mini
```

Run the command for your profile. Add `-e` to export the firmware binaries, and `-p COM_PORT -u` to flash them. Arduino CLI installs the platform and library versions specified in the selected profile automatically.

Add `--clean` to clean the compiler cache (rebuilds the project from scratch).

When a library gets upgraded in the `sketch.yaml` project configuration file, it might be necessary to run the following commands to ensure that the Arduino CLI has the most current information about available platforms and libraries:

```shell
arduino-cli core update-index
arduino-cli lib update-index
```

## Compile-time options

The available options are:

* `LILYGO_SI473X` - compile for [LILYGO T-Embed SI4732](hardware.md#lilygo-t-embed-si4732) hardware variant

To set an option, add the `--build-property` command line argument like this:

```shell
arduino-cli compile --build-property "compiler.cpp.extra_flags=-DLILYGO_SI473X" --jobs 8 -e -p COM_PORT -u ats-mini
```

## Using the make command

You can do all of the above using the `make` command as well:

```shell
LILYGO_SI473X=1 PORT=/dev/tty.usbmodem14401 make upload
```

When adding, removing, or renaming firmware source or header files, update the `SRC` and `HEADERS` lists in `ats-mini/Makefile` so `make` tracks the correct build dependencies.

## Decoding stack traces

To decode a stack trace (printed via serial port) use the following tool: <https://esphome.github.io/esp-stacktrace-decoder/>

## Monitoring CAT commands

Enable `Settings -> USB Port -> CAT TS-2000` and run (adjust the USB port):

```shell
socat -d -d -v PTY,link=/tmp/ttyCAT,rawer,echo=0 /dev/cu.usbmodem14401,rawer,echo=0,ispeed=921600,ospeed=921600 2> /tmp/cat.log
```

Connect the CAT application to `/tmp/ttyCAT`. Watch with `tail -f /tmp/cat.log`: `>` marks commands, `<` replies. Press **Ctrl+C** to stop the bridge.

## ESPConnect

[ESPConnect](https://thelastoutpostworkshop.github.io/ESPConnect/) is a browser-based tool to back up, flash and inspect ESP32 microcontrollers.

## Enabling the pre-commit hooks

1. Install `uv` <https://docs.astral.sh/uv/getting-started/installation/>
2. Run `uv sync`
3. run `uv run prek install`

## Adding a changelog entry

1. Install `uv` <https://docs.astral.sh/uv/getting-started/installation/>
2. Run `uv sync`
3. Create an entry:
   ```
   uv run towncrier create --edit ID.CATEGORY.md
   ```
   `ID` is an issue or a PR number, or `+STRING` if there is no issue/PR. `CATEGORY` is one of `added`, `changed`, `fixed`, etc. see the `tool.towncrier.type` sections in the `pyproject.toml` for the full list.

## Improving the documentation

1. Install `uv` <https://docs.astral.sh/uv/getting-started/installation/>
2. Run `uv sync`
3. Run a local webserver `uv run sphinx-autobuild docs/source docs/build` and open the http://127.0.0.1:8000 in a browser
4. Edit the Markdown files in `docs/source` folder and immediately see your changes reflected in the browser

## Web pages

The web UI templates live in `ats-mini/Page*.h`. Edit the HTML, CSS, and JavaScript inside the `R"HTML(...)HTML"` raw strings; no generation step is needed before compiling.

`PageCommon.h` contains the shared document layout, navigation, and styles. The other page headers contain each page and its repeated fragments. `Web.cpp` supplies the values and handles requests.

The renderer in `PageTemplate.h` replaces `{{name}}` with an HTML-escaped value for text or a quoted attribute. Use `{{{name}}}` only for trusted HTML fragments rendered by the firmware. Values are inserted once, so braces inside a value are not interpreted as another placeholder. These placeholders are not intended for JavaScript or CSS values.

Pages render into one output buffer. Pass repeated or nested content as a lazy fragment instead of building a separate HTML string:

```cpp
pageAppend(out, "<UL>{{{items}}}</UL>", {}, {
  {"items", [&](String &out) {
    for(const auto &name : names)
      pageAppend(out, "<LI>{{name}}</LI>", {{"name", name}});
  }}
});
```

The second list supplies callbacks for triple-brace placeholders. Callbacks run synchronously and write to the same buffer. Values and callbacks are borrowed: construct the lists in the render call and do not store them for later use.

## Theme editor

A terminal command <kbd>T</kbd> toggles a special mode that helps you pick the right colors faster without recompiling and flashing the firmware each time. When the theme editor is enabled, some screen elements are always visible (and various status icons change their state every couple of seconds):

![](_static/theme-editor.png)

Press <kbd>@</kbd> to print the current color theme to the serial console:

```shell
Color theme Default: x0000xFFFFxD69AxF800xD69Ax07E0xF800xF800xFFFFxFFFFx07E0xF800x001FxFFE0xD69AxD69AxD69Ax0000xD69AxD69AxF800xBEDFx0000xF800xFFFFxBEDFx105BxBEDFxBEDFxFFFFxD69AxF800xFFE0xD69AxFFFFxF800xC638
```

Then copy the theme to your favorite text editor, change the colors as you see (here is a handy [565 color picker](https://chrishewett.com/blog/true-rgb565-colour-picker/)).

To preview the theme, paste it to the serial console with the <kbd>^</kbd> character appended:

```shell
^x0000xFFFFxD69AxF800xD69Ax07E0xF800xF800xFFFFxFFFFx07E0xF800x001FxFFE0xD69AxD69AxD69Ax0000xD69AxD69AxF800xBEDFx0000xF800xFFFFxBEDFx105BxBEDFxBEDFxFFFFxD69AxF800xFFE0xD69AxFFFFxF800xC638
```

Once you are happy, add the resulting colors to `Theme.cpp`, or make the theme in the web [theme editor](manual.md#theme-editor), which keeps it on the receiver.

## Release process

1. Bump the `VER_APP` constant in the `Common.h` file
2. If the new version has a different preferences layout, bump `VER_SETTINGS`, `VER_BANDS` (bands and VFO slots), `VER_MEMORIES`, or `VER_STORAGE` as well (it will force the corresponding preferences section reset)
3. Generate the CHANGELOG.md by running `uv run towncrier build --version X.XX`
4. Add and commit the changes with a message like "Release X.XX", then push them to the repository
5. Once the build is complete, download, flash and test it!
6. Tag the release and push the tag `git tag -a vX.XX -m 'Version X.XX' && git push --follow-tags` (the tag should start with `v`!). Or run the **Build Firmware** workflow from the Actions page on `main`, with the revision empty: it tags the version in `Common.h` and publishes it.

UnleashedATS tags are `v<CFW version>-<ATS-Mini version>`, such as `v1.02-2.46`, with `VER_CFW` in `Common.h` holding the CFW version. A beta of an upcoming release is tagged `v1.02-2.46-beta1`, with `VER_BETA` set to the beta number (it is `0` for releases). The build publishes betas as prereleases, which only the beta update channel offers, with the CHANGELOG section of the release they lead to as their notes.

Increase `VER_OTA` in `Common.h` when a release requires USB flashing, such as after a partition-table or bootloader change. Keep the increased value in subsequent releases so users who skip versions still receive the USB requirement. Updates between different `VER_OTA` values require USB, including downgrades.

## Debug mode

UnleashedATS has a debug mode for testing and development. It is hidden on purpose: what it unlocks can put the receiver outside of what it is known to handle.

To toggle it, open *Settings → About* and **short press** the encoder (hold it for about half a second) three times. The receiver confirms with *Debug On* or *Debug Off*. A click still leaves the About screen as usual.

In debug mode, a **Debug** entry appears at the end of the Settings menu. Its title is the band the receiver is on, with a `*` when its limits differ from the defaults. Values marked **Auto** are left to the firmware; to edit one, click it, rotate, and click again.

* **Min**, **Max** - Lower and upper limit of the band (100 kHz steps on FM, 1 kHz steps on AM/SSB, faster when rotated quickly). They can go beyond what the SI4732 supports (30-150 MHz on FM, 100 kHz-35 MHz on AM): the receiver accepts them, but tuning outside its range may give noise, silence or no lock at all. The limits are saved and survive a restart.
* **Reset Band**, **Reset All Bands** - Put the original limits back.
* **Live Info** - A full screen of live readings: RSSI, SNR, FM pilot, stereo blend, multipath and frequency offset, AM antenna capacitor, AGC state and gain index, RDS group count, corrupt groups and most frequent group types, SI4732 part and firmware revision, CPU and I2C clocks, main loop time, free memory, uptime and battery voltage. Click or rotate to leave.
* **CPU** - 80, 160 or 240 MHz. Faster can help the web interface and lists, at the cost of battery life and heat.
* **I2C** - 400, 800 or 1000 kHz between the ESP32 and the SI4732.
* **FM SoftMute** - Fixed FM soft mute attenuation (0-31 dB), overriding DX Mode.
* **FM Seek RSSI**, **FM Seek SNR**, **AM Seek RSSI**, **AM Seek SNR** - Fixed seek thresholds, overriding DX Mode.
* **AM Antenna Cap** - Fixed antenna tuning capacitor value for AM (0-6143).
* **USB Log** - Print diagnostics, such as the steps of the station list downloads, on the USB port in ad hoc mode.
* **Show Welcome** - Show the welcome screen again on the next boot.
* **Erase DX Log**, **Erase Lists** - Delete the DX Watch log or the downloaded station lists.
* **Reinstall FW** - Download and install the latest release over Wi-Fi even if it is the version already running.
* **Reboot** - Restart the receiver.
* **Download Mode** - Restart into the ESP32 ROM bootloader, ready for esptool or the Flash Download Tool, without the BOOT button. Power cycle the receiver to leave it.
* **Debug Off** - Leave debug mode. Band limits stay changed until reset; the other overrides only apply in debug mode.

## Hidden game

UnleashedATS hides a small game, Skywave. To open it, go to *Settings → About*, rotate to the last page (Authors) and keep rotating the same way eight more steps.

Your antenna is at the bottom of the screen and the encoder moves it. Keep the radio wave bouncing up into the ionosphere until every layer is broken through: the F2 layer takes three hits, F1 two, E and D one. Each level opens the layers in another pattern, speeds the wave up and narrows the antenna, and clearing one gives back a life, up to five. Click to transmit and to pause, hold the encoder to leave. The best score is kept on the receiver, and the radio goes on playing meanwhile.
