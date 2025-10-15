/*
    adc.c
    By Dan Renardson for ENSC351
    Drivers for the MicroChip MCP3208 SPI ADC
*/

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <assert.h>
#include <sys/ioctl.h>
#include <linux/spi/spidev.h>

#include "hal/adc.h"

static int read_ch(int fd, int ch, uint32_t speed_hz) {

    uint8_t tx[3] = { 
        (uint8_t)(0x06 | ((ch & 0x04) >> 2)), // select channel, single ended
        (uint8_t)((ch & 0x03) << 6),
        0x00
    };

    uint8_t rx[3] = {0, 0, 0}; // create empty rx buffer

    struct spi_ioc_transfer tr = {
        .tx_buf = (unsigned long)tx,
        .rx_buf = (unsigned long)rx,
        .len = 3,
        .speed_hz = speed_hz,
        .bits_per_word = 8,
        .cs_change = 0
    };

    if (ioctl(fd, SPI_IOC_MESSAGE(1), &tr) < 1) return -1;

    return ((rx[1] & 0x0F) << 8) | rx[2];
}