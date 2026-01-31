#include "driver.h"
#include <fcntl.h>
#include <stdio.h>

int main(void) {
  kd_handle_t fd;
  kd_dev_t kd87a;

  if ((fd = kd_open("/dev/hidraw2")) < 0) {
    perror("kd_open");
    return 1;
  }
  kd_init(&kd87a);

  kd_set_color(&kd87a, 45, 184, 49);
  kd_set_mode(&kd87a, KD_MODE_STATIC);
  kd_set_brightness(&kd87a, KD_BR_4);
  kd_write(fd, &kd87a);
  kd_close(fd);

  return 0;
}
