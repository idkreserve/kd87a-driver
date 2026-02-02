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

#include "transport/std/std.h"
#include <unistd.h>

long kd_tr_write_std(void *ctx, void *buf, size_t size) {
  int fd = *(int *)ctx;
  return write(fd, buf, size);
}
