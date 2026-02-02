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
#include <fcntl.h>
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

  kd_set_color(&kd87a, 45, 184, 49);
  kd_set_color(&kd87a, 45, 184, 49);
  kd_set_mode(&kd87a, KD_MODE_STATIC);
  kd_set_brightness(&kd87a, KD_BR_4);
  kd_write(&tr, &kd87a, sizeof kd87a);
  kd_close(fd);

  return 0;
}
