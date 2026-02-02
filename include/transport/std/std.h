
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

#ifndef KD_DRIVER_TARNSPORT_STD_H
#define KD_DRIVER_TARNSPORT_STD_H

#include <stddef.h>

long kd_tr_write_std(void *ctx, void *buf, size_t size);

#endif
