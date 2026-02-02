// SPDX-License-Identifier: GPL-3.0-or-later
/*
 * kd87a-driver
 *
 * Copyright (C) 2026 idkreserve
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "driver.h"
#include "transport/std/std.h"
#include <stdio.h>

int main(void) {
  kd_transport_t tr;
  kd_handle_t fd;
  kd_dev_t kd87a;

  if ((fd = kd_open("/dev/hidraw2")) < 0) {
    perror("kd_open");
    return 1;
  }
  tr.write = kd_tr_write_std;
  tr.ctx = &fd;
  kd_init(&kd87a);

  static const kd_rgb_t keytab[] = {
      [KEY_F] = {.r = 184, .g = 45, 127},
      [KEY_ESC] = {.r = 0xff, .g = 0xff, .b = 0xff},
      [KEY_SPACE] = {.r = 45, .g = 184, .b = 49},
      [KEY_ENTER] = {.r = 227, .g = 133, .b = 25},
  };

  kd_write_keycolor(&tr, keytab, sizeof keytab / sizeof *keytab, KD_BR_4);
  kd_close(fd);

  return 0;
}
