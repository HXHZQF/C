#include "bldc.h"
#include "hal.h"

int main(void)
{
  hal_init();
  bldc_init(800, 2000);
  bldc_set_direction(BLDC_DIR_CW);
  bldc_enable_hall(0);
  bldc_start();
  while (1) {
    bldc_tick();
  }
  return 0;
}
