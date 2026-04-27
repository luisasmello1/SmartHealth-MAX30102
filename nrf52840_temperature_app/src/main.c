/*
 * nrf52840_temp_app/src/main.c
 * Temperature UART receiver on nRF52840 DK (Zephyr RTOS)
 *
 * Argon reads the temperature sensor using ADC.
 * Argon sends readings over UART Serial1.
 *
 * Wiring:
 *   Argon TX  -> nRF52840 DK P1.08
 *   Argon GND -> nRF52840 DK GND
 */

#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/printk.h>

#define ARGON_UART_NODE DT_NODELABEL(uart1)

int main(void)
{
    const struct device *uart = DEVICE_DT_GET(ARGON_UART_NODE);

    printk("\n=== Temperature Sensor Receiver (nRF52840 DK / Zephyr) ===\n");

    if (!device_is_ready(uart)) {
        printk("ERROR: UART1 not ready — check overlay configuration\n");
        return -1;
    }

    printk("Waiting for temperature data from Particle Argon...\n\n");

    unsigned char c;
    char line[128];
    int idx = 0;

    while (1) {
        if (uart_poll_in(uart, &c) == 0) {
            if (c == '\r') {
                continue;
            }

            if (c == '\n') {
                line[idx] = '\0';
                printk("From Argon: %s\n", line);
                idx = 0;
            } else if (idx < sizeof(line) - 1) {
                line[idx++] = c;
            }
        }

        k_sleep(K_MSEC(10));
    }

    return 0;
}
