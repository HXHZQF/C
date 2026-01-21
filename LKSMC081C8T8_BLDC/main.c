#include "mcu_hal.h"
#include "bldc_control.h"

int main(void)
{
    hal_init();
    bldc_init();
    bldc_start();
    while (1)
    {
        uint8_t hall = hal_hall_read();
        uint16_t ref = hal_speed_ref_read();
        bldc_update(hall, ref);
        hal_delay_ms(1);
    }
}
