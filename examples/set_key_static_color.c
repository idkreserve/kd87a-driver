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

  static const kd_rgb_t keytab[] = {
      [KEY_Z] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_ESC] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F1] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F2] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F3] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F4] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F5] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F6] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F7] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F8] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F9] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F10] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F11] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_F12] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_PRINTSCR] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_SCROLLLOCK] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_PAUSE] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_GRAVE] = {.r = 0xff, .g = 0xff, .b = 0xff},
  };

  kd_write_keycolor(fd, keytab, sizeof keytab / sizeof *keytab, KD_BR_4);

  return 0;
}
