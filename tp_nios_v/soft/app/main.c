#include <stdio.h>
#include <unistd.h>
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include "altera_avalon_i2c.h"

int main(void)
{
    ALT_AVALON_I2C_DEV_t *i2c;
    alt_u8 tx[2];
    alt_u8 rx[6];
    alt_16 x;
    int leds;

    i2c = alt_avalon_i2c_open("/dev/i2c_0");
    alt_avalon_i2c_master_target_set(i2c, 0x53);

    tx[0] = 0x00;
    alt_avalon_i2c_master_tx_rx(i2c, tx, 1, rx, 1, ALT_AVALON_I2C_NO_INTERRUPTS);
    printf("id = %x\n", rx[0]);

    tx[0] = 0x2D;
    tx[1] = 0x08;
    alt_avalon_i2c_master_tx(i2c, tx, 2, ALT_AVALON_I2C_NO_INTERRUPTS);

    while (1)
    {
        tx[0] = 0x32;
        alt_avalon_i2c_master_tx_rx(i2c, tx, 1, rx, 6, ALT_AVALON_I2C_NO_INTERRUPTS);
        x = (rx[1] << 8) + rx[0];

        if (x < -100)
            leds = 0x003;
        else if (x < -75)
            leds = 0x006;
        else if (x < -50)
            leds = 0x00C;
        else if (x < -25)
            leds = 0x018;
        else if (x < 25)
            leds = 0x030;
        else if (x < 50)
            leds = 0x060;
        else if (x < 75)
            leds = 0x0C0;
        else if (x < 100)
            leds = 0x180;
        else
            leds = 0x300;

        IOWR_ALTERA_AVALON_PIO_DATA(PIO_0_BASE, leds);
        usleep(50000);
    }

    return 0;
}