# Arduino Gate Counter

An Arduino Uno-based gate counter prototype designed to detect beam interruptions, update a 128×64 OLED display, and log counts to an SD card for later analysis.

## Project progression

| Sketch | Purpose |
| --- | --- |
| `sketch_nov03a/sketch_nov03a.ino` | Initial OLED and library initialization test; displays “Library Ready”. |
| `oledoriginaltest/oledoriginaltest.ino` | Static OLED interface test displaying a count label. |
| `oleddisplaytest/oleddisplaytest.ino` | Beam interruption detection, running object count, OLED updates, and serial output. |
| `sdcardloggertest/sdcardloggertest.ino` | Combined beam counter, OLED display, serial output, and SD card CSV logging. |

## Hardware

- Arduino Uno
- Beam sensor with a digital output
- 128×64 SSD1306 I2C OLED display
- SPI SD card module and SD card (for the logging sketch)
- Breadboard and jumper wires

## Libraries

Install these through the Arduino IDE Library Manager as needed. Versions below are those included in the original project archive, not newly tested dependencies.

- Adafruit BusIO (1.17.4)
- Adafruit GFX Library (1.13.0)
- Adafruit SSD1306 (2.5.17)
- SD (1.3.0)
- SSD1306Ascii (1.3.5)

The sketches also use the Arduino Wire and SPI libraries. Third-party library sources are not bundled in this repository.

## Signal connections

| Device | Arduino Uno signal |
| --- | --- |
| OLED SDA | A4 / SDA |
| OLED SCL | A5 / SCL |
| Beam sensor digital output | D4 |
| SD module CS | D10 |
| SD module MOSI | D11 |
| SD module MISO | D12 |
| SD module SCK | D13 |

Use a common ground and confirm the appropriate supply voltage and logic-level compatibility for each specific module before wiring. The OLED address in the sketches is `0x3C`.

## Getting started

1. Install the Arduino IDE and required libraries.
2. Open the desired `.ino` sketch in its matching folder.
3. Select Arduino Uno and the correct serial port.
4. Connect the hardware appropriate for that sketch, checking voltage requirements first.
5. Keep the beam clear when starting either counting sketch so it can establish the clear-beam state.
6. Upload the sketch and open the Serial Monitor at 9600 baud.

The SD logging sketch is designed to create or append to `COUNTS.CSV` with columns `count,elapsed_ms`. Elapsed time is measured from Arduino startup, not a wall-clock timestamp. The CSV can be opened in spreadsheet software such as Excel. Counts restart when the Arduino resets, while existing CSV data is retained.

## Development status

This repository documents prototype development and component tests. The source code has been preserved from the original archive, with the OLED counter sketch and folder renamed to remove a duplicated extension. Compilation and physical hardware operation have not been independently verified during repository preparation.
