#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

#define SPI_PORT spi0

// Pico physical pin 22 = GP17 = SPI0 CSn
// Pico physical pin 24 = GP18 = SPI0 SCK
// Pico physical pin 25 = GP19 = SPI0 TX / MOSI
#define PIN_CS   17
#define PIN_SCK  18
#define PIN_MOSI 19

uint16_t sprite_data[256] = {
    0x0000, 0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x6204, 0x6204, 0x6204, 0xFED7, 0x6204, 0xFED7, 0xFED7, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x6204, 0xFED7, 0x6204, 0xFED7, 0xFED7, 0xFED7, 0x6204, 0xFED7, 0xFED7, 0xFED7, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x6204, 0xFED7, 0x6204, 0x6204, 0xFED7, 0x6204, 0xFED7, 0xFED7, 0xFED7, 0x6204, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x6204, 0xFED7, 0xFED7, 0x6204, 0x6204, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0xFED7, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0xF800, 0xF800, 0xF800, 0x001F, 0xF800, 0xF800, 0xF800, 0x001F, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xF800, 0xF800, 0xF800, 0xF800, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0xF800, 0x001F, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xFED7, 0xFED7, 0xF800, 0x001F, 0xFFE0, 0x001F, 0x001F, 0x001F, 0xFFE0, 0x001F, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xFED7, 0xFED7, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0xFED7, 0xFED7, 0xF800, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0xF800, 0xF800, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x001F, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x6204, 0x6204, 0x6204, 0x6204, 0x0000, 0x0000, 0x6204, 0x6204, 0x6204, 0x6204, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x6204, 0x6204, 0x6204, 0x6204, 0x6204, 0x0000, 0x0000, 0x6204, 0x6204, 0x6204, 0x6204, 0x6204, 0x0000, 0x0000, 0x0000
};

// State machine states
enum states {
    start,
    normalMode,
    rotate90Mode,
    rotate180Mode,
    rotate270Mode
} state;


// Sends one 16-bit RGB565 pixel
void send_pixel(uint16_t pixel) {
    spi_write16_blocking(SPI_PORT, &pixel, 1);
}


// Normal sprite order
void send_sprite_normal() {
    gpio_put(PIN_CS, 0);

    for (int i = 0; i < 256; i++) {
        send_pixel(sprite_data[i]);
    }

    gpio_put(PIN_CS, 1);
}


// Send sprite rotated 90 degrees
void send_sprite_90() {
    gpio_put(PIN_CS, 0);

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int old_x = y;
            int old_y = 15 - x;
            int index = old_y * 16 + old_x;

            send_pixel(sprite_data[index]);
        }
    }

    gpio_put(PIN_CS, 1);
}


// Send sprite rotated 180 degrees
void send_sprite_180() {
    gpio_put(PIN_CS, 0);

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int old_x = 15 - x;
            int old_y = 15 - y;
            int index = old_y * 16 + old_x;

            send_pixel(sprite_data[index]);
        }
    }

    gpio_put(PIN_CS, 1);
}


// Send sprite rotated 270 degrees
void send_sprite_270() {
    gpio_put(PIN_CS, 0);

    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            int old_x = 15 - y;
            int old_y = x;
            int index = old_y * 16 + old_x;

            send_pixel(sprite_data[index]);
        }
    }

    gpio_put(PIN_CS, 1);
}


// State machine tick function
void Tick() {
    // State transitions
    switch (state) {
        case start:
            state = normalMode;
            break;

        case normalMode:
            state = rotate90Mode;
            break;

        case rotate90Mode:
            state = rotate180Mode;
            break;

        case rotate180Mode:
            state = rotate270Mode;
            break;

        case rotate270Mode:
            state = normalMode;
            break;

        default:
            state = start;
            break;
    }

    // State actions
    switch (state) {
        case start:
            break;

        case normalMode:
            send_sprite_normal();
            break;

        case rotate90Mode:
            send_sprite_90();
            break;

        case rotate180Mode:
            send_sprite_180();
            break;

        case rotate270Mode:
            send_sprite_270();
            break;

        default:
            break;
    }
}


int main() {
    stdio_init_all();

    // Initialize SPI
    spi_init(SPI_PORT, 500000);

    // 16-bit SPI, mode 0, MSB first
    spi_set_format(
        SPI_PORT,
        16,
        SPI_CPOL_0,
        SPI_CPHA_0,
        SPI_MSB_FIRST
    );

    // Set SPI pins
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    // Set CS pin as output
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1);

    sleep_ms(1000);

    // Start state machine
    state = start;

    while (true) {
        Tick();
        sleep_ms(1000);
    }

    return 0;
}