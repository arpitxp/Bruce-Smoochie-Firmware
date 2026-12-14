# Build Bruce for Smoochie

This repository is a public fork of the Bruce firmware source. It includes the upstream GitHub Actions workflow for building selected ESP32 environments.

## Build firmware for the Bruce Smoochie ESP32-S3 project

1. Fork this repository to your GitHub account.
2. Open **Actions** and select **Manual Build (Select Environment)**.
3. Choose the branch you want to build and select `bruce-smoochie-s3` as the environment.
4. Select **Run workflow** and wait for the build to finish successfully.
5. Open the completed run and download the **Bruce-bruce-smoochie-s3** artifact. The workflow currently keeps artifacts for one day, so download it soon after the run.

The workflow compiles source code and provides a firmware artifact. It does not flash a device automatically. Flash only a firmware image built for the exact hardware revision you own, using the Bruce-supported flashing method for that board.

## Important hardware compatibility note

The upstream `smoochiee-board` environment is for a different board. It expects a BQ25896 power-management IC and different GPIO wiring. The Bruce Smoochie project uses an ESP32-S3-WROOM-1 N16R8, an ST7789 172 x 320 display, a TP4056 charger, and a resistor-divider battery input. Use `bruce-smoochie-s3` for this project.

### Battery gauge wiring correction

GPIO42 is not an ADC-capable pin on the ESP32-S3. The project schematic and pinout previously showed the battery divider on GPIO42, which cannot produce a battery reading. In the `bruce-smoochie-s3` profile, the divider midpoint is GPIO10 (ADC1). GPIO42 remains the SD-card chip-select pin.

The display reset line also moves from GPIO10 to GPIO43 so GPIO10 can read the divider. This change requires rewiring: connect display RES to GPIO43 and the midpoint of the two 100 kΩ battery-divider resistors to GPIO10. Connect the top resistor to battery positive and the bottom resistor to ground. Keep all grounds common. Do not connect the battery divider midpoint to GPIO42. The build guide does not replace checking the actual board wiring before power-up.

The divider configuration assumes two equal 100 kΩ resistors, a single-cell Li-ion battery, and a measurement range of 3.3–4.2 V. A different divider ratio or battery chemistry needs matching firmware settings.

This repository includes a project-specific PlatformIO environment under `boards/bruce-smoochie-s3/`. Review its pin map against your assembled device before flashing. Do not use the upstream `smoochiee-board` artifact for this project.

## Build locally

Install Git, Python, and PlatformIO, then run:

```sh
git clone https://github.com/arpitxp/Bruce-Smoochie-Firmware.git
cd Bruce-Smoochie-Firmware
git submodule update --init --recursive
python -m pip install platformio
pio run -e bruce-smoochie-s3
```

To add a feature, make a branch, edit the source or board configuration, build for the intended environment, and open a pull request with the board model and hardware validation details.

## License

Bruce firmware is distributed under the GNU Affero General Public License v3.0. Review the repository license and the licenses of included dependencies before redistributing modified firmware or offering it as a network service.
