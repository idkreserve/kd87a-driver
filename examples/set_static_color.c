#include "driver.h"
#include <fcntl.h>
#include <stdio.h>

int main(void) {
  int fd;
  kd_dev_t kd87a;

  if ((fd = open("/dev/hidraw2", O_RDWR)) < 0) {
    perror("kd_open");
    return 1;
  }
  kd_init(&kd87a);

  kd_set_color(&kd87a, 127, 0, 0xff);
  kd_set_mode(&kd87a, KD_MODE_STATIC);
  kd_set_brightness(&kd87a, KD_BR_4);
  kd_write(fd, &kd87a);

  return 0;
}
