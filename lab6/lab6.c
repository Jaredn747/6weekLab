#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"

// SPI Defines matching your FPGA constraints
#define SPI_PORT spi0
#define PIN_SCK  18
#define PIN_MOSI 19
#define PIN_CS   17

int main() {
    stdio_init_all();

    // 1. Initialize SPI port at 5 MHz
    spi_init(SPI_PORT, 5000000);

    // 2. Set SPI format: 16 data bits, CPOL=0, CPHA=0, MSB first
    spi_set_format(SPI_PORT, 16, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);

    // 3. Initialize SCK and MOSI pins for SPI function
    gpio_set_function(PIN_SCK, GPIO_FUNC_SPI);
    gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);

    // 4. Initialize Chip Select (CS) as a standard GPIO output
    gpio_init(PIN_CS);
    gpio_set_dir(PIN_CS, GPIO_OUT);
    gpio_put(PIN_CS, 1); // CS is active low, start high (idle)

    // 5. Create a test sprite (16x16 = 256 pixels)
    // 0xF800 is Red in RGB565
    uint16_t sprite_data[256];
    for (int i = 0; i < 256; i++) {
        sprite_data[i] = 0xF800; 
    }

    while (true) {
        // Pull CS low to begin transfer
        gpio_put(PIN_CS, 0);

        // Send 256 pixels (16-bit each)
        spi_write16_blocking(SPI_PORT, sprite_data, 256);

        // Pull CS high to end transfer
        gpio_put(PIN_CS, 1);

        // Refresh every second
        sleep_ms(1000);
    }

    return 0;
}