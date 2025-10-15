// Main program to build the application
// Has main(); does initialization and cleanup and perhaps some basic logic.

#include <stdio.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <assert.h>
#include <sys/ioctl.h>
#include <stdbool.h>
#include <linux/spi/spidev.h>

#include "badmath.h"
#include "hal/button.h"



int main()
{
    // print welcome messages
    printf("Hello embedded world, from Dan Renardson!\n");
    printf("When the LEDs light up, press the joystick in that direction!\n");
    printf("(Press left or right to exit)\n");

    // Initialize all modules; HAL modules first
    button_init();
    badmath_init();
    //adc_init();

    // initialize SPI for ADC
    const char* dev = "/dev/spidev0.0";
    uint8_t mode = 0; // SPI mode 0
    uint8_t bits = 8;
    uint32_t speed = 250000; // Hz

    // Open the device (treated like a file)
    int fd = open(dev, O_RDWR);
    if(fd < 0) {
        perror("Failed to open SPI device");
        return 1;
    }
    
    // Set SPI mode
    if (ioctl(fd, SPI_IOC_WR_MODE, &mode) == -1) { 
        perror("Failed to set SPI mode");
        return 1; 
    }

    // set bits per word
    if (ioctl(fd, SPI_IOC_WR_BITS_PER_WORD, &bits) == -1) { 
        perror("Failed to set SPI bits per word");
        return 1; 
    }
    
    // set speed
    if (ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) == -1) {
        perror("Failed to set SPI max speed"); 
        return 1; 
    }

    // read from the ADC channels
    int ch0 = read_ch(fd, 0, speed);
    int ch1 = read_ch(fd, 1, speed);

    close(fd);
    return 0;
}

// old starter code
/*
    void foo() {
        int data[3];    
        for (int i = 0; i <= 3; i++) {
            data[i] = 10;
            printf("Value: %d\n", data[i]);
        }
    }

    // Main program logic:
    for (int i = 0; i < 10; i++) {
        printf("  -> Reading button time %d = %d\n", i, button_is_button_pressed());
    }

    for (int i = 0; i <= 35; i++) {
        int ans = badmath_factorial(i);
        printf("%4d! = %6d\n", i, ans);
    }

    // Cleanup all modules (HAL modules last)
    badmath_cleanup();
    button_cleanup();

    printf("!!! DONE !!!\n"); 

    // Some bad code to try out and see what shows up.
    #if 0
        // Test your linting setup
        //   - You should see a warning underline in VS Code
        //   - You should see compile-time errors when building (-Wall -Werror)
        // (Linting using clang-tidy; see )
        int x = 0;
        if (x = 10) {
        }
    #endif
    #if 1
        // Demonstrate -fsanitize=address (enabled in the root CMakeFiles.txt)
        // Compile and run this code. Should see warning at compile time; error at runtime.
        foo();

    #endif
*/