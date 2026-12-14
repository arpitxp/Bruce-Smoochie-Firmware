#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <Arduino.h>
#include <Wire.h>

namespace {
constexpr int8_t SELECT_BUTTON = 48;
constexpr int8_t DOWN_BUTTON = 13;
constexpr int8_t LEFT_BUTTON = 47;
constexpr int8_t RIGHT_BUTTON = 21;
constexpr int8_t UP_BUTTON = 14;

DeviceButtons buttonsConfig() {
    DeviceButtons buttons{LEFT_BUTTON, RIGHT_BUTTON, UP_BUTTON, DOWN_BUTTON, SELECT_BUTTON};
    buttons.pullup = false; // external 10 kOhm pull-ups
    return buttons;
}
} // namespace

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.buzzer = GPIO_NUM_NC;
    bruceConfigPins.irRx = 4;
    bruceConfigPins.irTx = 5;
    bruceConfigPins.badusb_bus = {GPIO_NUM_NC, GPIO_NUM_NC};
    bruceConfigPins.uart_bus = {GPIO_NUM_NC, GPIO_NUM_NC};
    bruceConfigPins.gps_bus = {static_cast<gpio_num_t>(39), static_cast<gpio_num_t>(40)};

    bruceConfigPins.CC1101_bus = {
        static_cast<gpio_num_t>(18), static_cast<gpio_num_t>(8), static_cast<gpio_num_t>(17),
        static_cast<gpio_num_t>(15), static_cast<gpio_num_t>(16), static_cast<gpio_num_t>(6)
    };
    bruceConfigPins.NRF24_bus = {
        static_cast<gpio_num_t>(36), static_cast<gpio_num_t>(38), static_cast<gpio_num_t>(37),
        static_cast<gpio_num_t>(35), static_cast<gpio_num_t>(7)
    };

    bruceConfigPins.sys_i2c = {static_cast<gpio_num_t>(2), static_cast<gpio_num_t>(1)};
    bruceConfigPins.i2c_bus = bruceConfigPins.sys_i2c;
    bruceConfigPins.PN532_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
    bruceConfigPins.SDCARD_bus = {GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC, GPIO_NUM_NC};
    bruceConfigPins.outer_bus = {
        static_cast<gpio_num_t>(12), GPIO_NUM_NC, static_cast<gpio_num_t>(11), GPIO_NUM_NC
    };

    hal_buttons_init(buttonsConfig(), 5);
    pinMode(bruceConfigPins.CC1101_bus.cs, OUTPUT);
    digitalWrite(bruceConfigPins.CC1101_bus.cs, HIGH);
    pinMode(bruceConfigPins.NRF24_bus.cs, OUTPUT);
    digitalWrite(bruceConfigPins.NRF24_bus.cs, HIGH);

    Wire.setPins(bruceConfigPins.sys_i2c.sda, bruceConfigPins.sys_i2c.scl);
    Wire.begin(bruceConfigPins.sys_i2c.sda, bruceConfigPins.sys_i2c.scl);
    setSysI2CBus(&Wire);
    bruceConfigPins.rfModule = CC1101_SPI_MODULE;
    bruceConfigPins.rfidModule = PN532_I2C_MODULE;
}

void _post_setup_gpio() {
    hal_bright_attach(TFT_BL);
    hal_bright_set(TFT_BL, 100);
}
void _setBrightness(uint8_t brightness) { hal_bright_set(TFT_BL, brightness); }
void InputHandler(void) { hal_buttons_poll_5(buttonsConfig()); }
void powerOff() {}
void checkReboot() {}
