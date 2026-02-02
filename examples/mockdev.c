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
#include <stdio.h>
#include <string.h>

#define BUFSIZE 200

long kd_tr_write_buf(void *ctx, void *buf, size_t size);

static char buf[BUFSIZE];

int main(void) {
  kd_transport_t tr = {.write = kd_tr_write_buf, .ctx = buf};
  kd_dev_t kd87a;

  kd_init(&kd87a);
  kd_set_mode(&kd87a, KD_MODE_STATIC);
  kd_set_brightness(&kd87a, KD_BR_4);
  kd_write(&tr, &kd87a, sizeof kd87a);

  for (size_t i = 0; i < BUFSIZE; i++)
    printf("%c\n", buf[i]);

  return 0;
}

long kd_tr_write_buf(void *ctx, void *buf, size_t size) {
  memcpy(ctx, buf, size);
  return 0;
}
