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

#ifndef KD_DRIVER_DRIVER_H
#define KD_DRIVER_DRIVER_H

#include "transport.h"
#include <stddef.h>
#include <stdint.h>

#define KD_HID_REPORT_SIZE 64

/* values observed on device, meaning unknown */
#define KD_TRUE 0x01
#define KD_HID_PACK_ID 0x01
#define KD_HID_ATOMIC_MODE 0x07
#define KD_HID_RGB_MODE 0x09
#define KD_HID_KEYCOLOR_MODE 0x36
#define KD_HID_KEYCOLOR_TERMINATE_MODE 0x12

#define KD_BR_0 0x00
#define KD_BR_1 0x01
#define KD_BR_2 0x02
#define KD_BR_3 0x03
#define KD_BR_4 0x04

#define KD_MODE_STATIC 0x00
#define KD_MODE_NEON 0x03
#define KD_MODE_BREATH 0x01
#define KD_MODE_WAVES 0x02
#define KD_MODE_FLICKER 0x09
#define KD_MODE_RADAR 0x04
#define KD_MODE_RIPPLE 0x0e
#define KD_MODE_RUNNING_LINE 0x0f
#define KD_MODE_SHINE 0x07
#define KD_MODE_RIPPLE_ACTIVE 0x08
#define KD_MODE_INTERACTIVE 0x06
#define KD_MODE_CROSS 0x0b
#define KD_MODE_FIREWORK 0x10
#define KD_MODE_FAST_RESPONSE 0x0c
#define KD_MODE_KEYCODE 0x0a

#define KD_SPEED_1 0x00
#define KD_SPEED_2 0x01
#define KD_SPEED_3 0x02
#define KD_SPEED_4 0x03
#define KD_SPEED_5 0x04

#define KD_DIRECTION_LEFT 0x01
#define KD_DIRECTION_RIGHT 0x00
#define KD_DIRECTION_TOP 0x02
#define KD_DIRECTION_BOTTOM 0x03
#define KD_DIRECTION_INSIDE 0x05
#define KD_DIRECTION_OUTSIDE 0x04
#define KD_DIRECTION_RIGHT_ALT 0x06
#define KD_DIRECTION_LEFT_ALT 0x07

typedef int kd_handle_t;

typedef enum {
  KEY_ESC,
  KEY_F1,
  KEY_F2,
  KEY_F3,
  KEY_F4,
  KEY_F5,
  KEY_F6,
  KEY_F7,
  KEY_F8,
  KEY_F9,
  KEY_F10,
  KEY_F11,
  KEY_F12,

  KEY_GRAVE,
  KEY_1,
  KEY_2,
  KEY_3,
  KEY_4,
  KEY_5,
  KEY_6,
  KEY_7,
  KEY_8,
  KEY_9,
  KEY_0,
  KEY_MINUS,
  KEY_EQUAL,
  KEY_BACKSPACE,

  KEY_TAB,
  KEY_Q,
  KEY_W,
  KEY_E,
  KEY_R,
  KEY_T,
  KEY_Y,
  KEY_U,
  KEY_I,
  KEY_O,
  KEY_P,
  KEY_LBRACKET,
  KEY_RBRACKET,
  KEY_BACKSLASH,

  KEY_CAPSLOCK,
  KEY_A,
  KEY_S,
  KEY_D,
  KEY_F,
  KEY_G,
  KEY_H,
  KEY_J,
  KEY_K,
  KEY_L,
  KEY_SEMICOLON,
  KEY_APOSTROPHE,
  KEY_ENTER,

  KEY_LSHIFT,
  KEY_Z,
  KEY_X,
  KEY_C,
  KEY_V,
  KEY_B,
  KEY_N,
  KEY_M,
  KEY_COMMA,
  KEY_DOT,
  KEY_SLASH,
  KEY_RSHIFT,

  KEY_LCTRL,
  KEY_SUPER,
  KEY_LALT,
  KEY_SPACE,
  KEY_RALT,
  KEY_FN,
  KEY_MENU,
  KEY_RCTRL,

  KEY_PRINTSCR,
  KEY_SCROLLLOCK,
  KEY_PAUSE,
  KEY_INSERT,
  KEY_DELETE,
  KEY_HOME,
  KEY_END,
  KEY_PAGEUP,
  KEY_PAGEDOWN,
  KEY_UP,
  KEY_LEFT,
  KEY_DOWN,
  KEY_RIGHT,
} kd_key_t;

typedef struct {
  uint8_t r;
  uint8_t g;
  uint8_t b;
} kd_rgb_t;

typedef struct {
  uint8_t id;
  uint8_t code;
  uint8_t pad0[3];
  uint8_t mode_separator;
  uint8_t mode;
  uint8_t brightness;
  uint8_t speed;
  uint8_t r;
  uint8_t g;
  uint8_t b;
  uint8_t pad1[3];
  uint8_t direction;
  uint8_t allrgb;
  uint8_t rest[47];
} kd_dev_t;

_Static_assert(sizeof(kd_dev_t) == KD_HID_REPORT_SIZE,
               "kd_dev_t must be 64 bytes");

kd_handle_t kd_open(char *hidraw);
void kd_close(kd_handle_t fd);
void kd_init(kd_dev_t *kb);
int kd_write_color(kd_transport_t *tr, kd_dev_t *kb, uint8_t r, uint8_t g,
                   uint8_t b);
int kd_write_allrgb(kd_transport_t *tr, kd_dev_t *kb);
int kd_write_brightness(kd_transport_t *tr, kd_dev_t *kb, uint8_t br);
int kd_write_mode(kd_transport_t *tr, kd_dev_t *kb, uint8_t mode);
int kd_write_speed(kd_transport_t *tr, kd_dev_t *kb, uint8_t speed);
int kd_write_direction(kd_transport_t *tr, kd_dev_t *kb, uint8_t d);

int kd_write_keycolor(kd_transport_t *tr, const kd_rgb_t *keytab,
                      size_t tabsize, uint8_t brightness);

void kd_set_color(kd_dev_t *kb, uint8_t r, uint8_t g, uint8_t b);
void kd_set_allrgb(kd_dev_t *kb);
void kd_set_brightness(kd_dev_t *kb, uint8_t br);
void kd_set_mode(kd_dev_t *kb, uint8_t mode);
void kd_set_speed(kd_dev_t *kb, uint8_t speed);
void kd_set_direction(kd_dev_t *kb, uint8_t d);

int kd_write(kd_transport_t *tf, void *buf, size_t size);

#endif
