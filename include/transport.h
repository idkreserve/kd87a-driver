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

#ifndef KD_DRIVER_TRANSPORT_H
#define KD_DRIVER_TRANSPORT_H

#include <stddef.h>

typedef long (*kd_write_fn)(void *ctx, void *buf, size_t size);

typedef struct {
  kd_write_fn write;
  void *ctx;
} kd_transport_t;

#endif
