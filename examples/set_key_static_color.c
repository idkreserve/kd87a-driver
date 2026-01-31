#include "driver.h"
#include <stdio.h>

int main(void) {
  kd_handle_t fd;
  kd_dev_t kd87a;

  if ((fd = kd_open("/dev/hidraw2")) < 0) {
    perror("kd_open");
    return 1;
  }
  kd_init(&kd87a);

  static const kd_rgb_t keytab[] = {
      [KEY_F] = {.r = 184, .g = 45, 127},
      [KEY_ESC] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_SPACE] = {.r = 45, .g = 184, .b = 49},
      [KEY_ENTER] = {.r = 227, .g = 133, .b = 25},
  };

  kd_write_keycolor(fd, keytab, sizeof keytab / sizeof *keytab, KD_BR_4);
  kd_close(fd);

  return 0;
}
