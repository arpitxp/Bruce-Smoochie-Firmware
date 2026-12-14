# Build Bruce for Smoochie

This repository is a public fork of the Bruce firmware source. It includes the upstream GitHub Actions workflow for building selected ESP32 environments.

## Build a Smoochiee firmware artifact on GitHub

1. Fork this repository to your GitHub account.
2. Open **Actions** and select **Manual Build (Select Environment)**.
3. Choose the branch you want to build and select **smoochiee-board** as the environment.
4. Select **Run workflow** and wait for the build to finish successfully.
5. Open the completed run and download the **Bruce-smoochiee-board** artifact. The workflow currently keeps artifacts for one day, so download it soon after the run.

The workflow compiles source code and provides a firmware artifact. It does not flash a device automatically. Flash only a firmware image built for the exact hardware revision you own, using the Bruce-supported flashing method for that board.

## Important hardware compatibility note

The upstream smoochiee-board environment is for the upstream Smoochiee board. It is not automatically compatible with a custom ESP32-S3 project just because both use an ESP32-S3. The repository also contains an esp32-s3-n16r8-st7789v environment configured for a 240 x 320 ST7789V display and XPT2046 touch controller. Check that configuration against your actual display, buttons, and peripheral wiring before building or flashing.

For a custom Smoochie build, first add or adapt a PlatformIO board environment under boards/ with the correct chip, flash and PSRAM settings, display driver and resolution, GPIO pin map, buttons, and attached modules. Add that environment to the manual workflow's environment list. Build it, then test the display and each peripheral on the matching hardware before sharing the firmware as a ready-to-flash release. Do not flash an image built for a different board profile.

## Build locally

Install Git, Python, and PlatformIO, then run:

```sh
git clone https://github.com/arpitxp/Bruce-Smoochie-Firmware.git
cd Bruce-Smoochie-Firmware
git submodule update --init --recursive
python -m pip install platformio
pio run -e smoochiee-board
```

Replace smoochiee-board with the exact environment name for your hardware. To add a feature, make a branch, edit the source or board configuration, build for the intended environment, and open a pull request with the board model and test results.

## License

Bruce firmware is distributed under the GNU Affero General Public License v3.0. Review the repository license and the licenses of included dependencies before redistributing modified firmware or offering it as a network service.
