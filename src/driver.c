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
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define KD_KEY_N 87 /* TKL Keyboard */
#define KD_HID_KEYCODE_REPORT_SIZE 91

/* values observed on device, meaning unknown */
#define KD_TRUE 0x01
#define KD_HID_PACK_ID 0x01
#define KD_HID_ATOMIC_MODE 0x07
#define KD_HID_RGB_MODE 0x09
#define KD_HID_KEYCOLOR_MODE 0x36
#define KD_HID_KEYCOLOR_TERMINATE_MODE 0x12

typedef struct {
  uint8_t id;
  uint8_t code1;
  uint8_t pad[2];
  uint8_t code2;
  uint8_t code3;
  kd_rgb_t key_1;
  kd_rgb_t key_2;
  kd_rgb_t key_3;
  kd_rgb_t key_4;
  kd_rgb_t key_5;
  kd_rgb_t key_6;
  kd_rgb_t key_7;
  kd_rgb_t key_8;
  kd_rgb_t key_9;
  kd_rgb_t key_10;
  kd_rgb_t key_11;
  kd_rgb_t key_12;
  kd_rgb_t key_13;
  kd_rgb_t key_14;
  kd_rgb_t key_15;
  kd_rgb_t key_16;
  kd_rgb_t key_17;
  kd_rgb_t key_18;
  uint8_t rest[31];
} kd_key_addr_t;

_Static_assert(sizeof(kd_key_addr_t) == KD_HID_KEYCODE_REPORT_SIZE,
               "kd_key_addr_t must be 91 bytes");

static int kd_write_keypack(kd_handle_t fd, const kd_key_addr_t *addr);
static int kd_send_terminate(kd_handle_t fd);

static const size_t key_offset[] = {
    [KEY_ESC] = offsetof(kd_key_addr_t, key_1),
    [KEY_F1] = offsetof(kd_key_addr_t, key_3),
    [KEY_F2] = offsetof(kd_key_addr_t, key_4),
    [KEY_F3] = offsetof(kd_key_addr_t, key_5),
    [KEY_F4] = offsetof(kd_key_addr_t, key_6),
    [KEY_F5] = offsetof(kd_key_addr_t, key_8),
    [KEY_F6] = offsetof(kd_key_addr_t, key_9),
    [KEY_F7] = offsetof(kd_key_addr_t, key_10),
    [KEY_F8] = offsetof(kd_key_addr_t, key_11),
    [KEY_F9] = offsetof(kd_key_addr_t, key_12),
    [KEY_F10] = offsetof(kd_key_addr_t, key_13),
    [KEY_F11] = offsetof(kd_key_addr_t, key_14),
    [KEY_F12] = offsetof(kd_key_addr_t, key_15),
    [KEY_PRINTSCR] = offsetof(kd_key_addr_t, key_16),
    [KEY_SCROLLLOCK] = offsetof(kd_key_addr_t, key_17),
    [KEY_PAUSE] = offsetof(kd_key_addr_t, key_18),
    [KEY_GRAVE] = offsetof(kd_key_addr_t, key_5),
    [KEY_1] = offsetof(kd_key_addr_t, key_6),
    [KEY_2] = offsetof(kd_key_addr_t, key_7),
    [KEY_3] = offsetof(kd_key_addr_t, key_8),
    [KEY_4] = offsetof(kd_key_addr_t, key_9),
    [KEY_5] = offsetof(kd_key_addr_t, key_10),
    [KEY_6] = offsetof(kd_key_addr_t, key_11),
    [KEY_7] = offsetof(kd_key_addr_t, key_12),
    [KEY_8] = offsetof(kd_key_addr_t, key_13),
    [KEY_9] = offsetof(kd_key_addr_t, key_14),
    [KEY_0] = offsetof(kd_key_addr_t, key_15),
    [KEY_MINUS] = offsetof(kd_key_addr_t, key_16),
    [KEY_EQUAL] = offsetof(kd_key_addr_t, key_17),
    [KEY_BACKSPACE] = offsetof(kd_key_addr_t, key_1),
    [KEY_INSERT] = offsetof(kd_key_addr_t, key_2),
    [KEY_HOME] = offsetof(kd_key_addr_t, key_3),
    [KEY_PAGEUP] = offsetof(kd_key_addr_t, key_4),
    [KEY_TAB] = offsetof(kd_key_addr_t, key_9),
    [KEY_Q] = offsetof(kd_key_addr_t, key_10),
    [KEY_W] = offsetof(kd_key_addr_t, key_11),
    [KEY_E] = offsetof(kd_key_addr_t, key_12),
    [KEY_R] = offsetof(kd_key_addr_t, key_13),
    [KEY_T] = offsetof(kd_key_addr_t, key_14),
    [KEY_Y] = offsetof(kd_key_addr_t, key_15),
    [KEY_U] = offsetof(kd_key_addr_t, key_16),
    [KEY_I] = offsetof(kd_key_addr_t, key_17),
    [KEY_O] = offsetof(kd_key_addr_t, key_18),
    [KEY_P] = offsetof(kd_key_addr_t, key_1),
    [KEY_LBRACKET] = offsetof(kd_key_addr_t, key_2),
    [KEY_RBRACKET] = offsetof(kd_key_addr_t, key_3),
    [KEY_BACKSLASH] = offsetof(kd_key_addr_t, key_5),
    [KEY_DELETE] = offsetof(kd_key_addr_t, key_6),
    [KEY_END] = offsetof(kd_key_addr_t, key_7),
    [KEY_PAGEDOWN] = offsetof(kd_key_addr_t, key_8),
    [KEY_CAPSLOCK] = offsetof(kd_key_addr_t, key_13),
    [KEY_A] = offsetof(kd_key_addr_t, key_15),
    [KEY_S] = offsetof(kd_key_addr_t, key_16),
    [KEY_D] = offsetof(kd_key_addr_t, key_17),
    [KEY_F] = offsetof(kd_key_addr_t, key_18),
    [KEY_G] = offsetof(kd_key_addr_t, key_1),
    [KEY_H] = offsetof(kd_key_addr_t, key_2),
    [KEY_J] = offsetof(kd_key_addr_t, key_3),
    [KEY_K] = offsetof(kd_key_addr_t, key_4),
    [KEY_L] = offsetof(kd_key_addr_t, key_5),
    [KEY_SEMICOLON] = offsetof(kd_key_addr_t, key_6),
    [KEY_APOSTROPHE] = offsetof(kd_key_addr_t, key_7),
    [KEY_ENTER] = offsetof(kd_key_addr_t, key_9),
    [KEY_LSHIFT] = offsetof(kd_key_addr_t, key_17),
    [KEY_Z] = offsetof(kd_key_addr_t, key_1),
    [KEY_X] = offsetof(kd_key_addr_t, key_2),
    [KEY_C] = offsetof(kd_key_addr_t, key_3),
    [KEY_V] = offsetof(kd_key_addr_t, key_4),
    [KEY_B] = offsetof(kd_key_addr_t, key_5),
    [KEY_N] = offsetof(kd_key_addr_t, key_6),
    [KEY_M] = offsetof(kd_key_addr_t, key_7),
    [KEY_COMMA] = offsetof(kd_key_addr_t, key_8),
    [KEY_DOT] = offsetof(kd_key_addr_t, key_9),
    [KEY_SLASH] = offsetof(kd_key_addr_t, key_10),
    [KEY_RSHIFT] = offsetof(kd_key_addr_t, key_13),
    [KEY_UP] = offsetof(kd_key_addr_t, key_15),
    [KEY_LCTRL] = offsetof(kd_key_addr_t, key_3),
    [KEY_SUPER] = offsetof(kd_key_addr_t, key_4),
    [KEY_LALT] = offsetof(kd_key_addr_t, key_5),
    [KEY_SPACE] = offsetof(kd_key_addr_t, key_9),
    [KEY_RALT] = offsetof(kd_key_addr_t, key_13),
    [KEY_FN] = offsetof(kd_key_addr_t, key_14),
    [KEY_MENU] = offsetof(kd_key_addr_t, key_15),
    [KEY_RCTRL] = offsetof(kd_key_addr_t, key_16),
    [KEY_LEFT] = offsetof(kd_key_addr_t, key_18),
    [KEY_DOWN] = offsetof(kd_key_addr_t, key_1),
    [KEY_RIGHT] = offsetof(kd_key_addr_t, key_2),
};

/* increment values to distinguish 0 from undefined */
static const uint8_t packid[] = {
    [KEY_ESC] = 1,       [KEY_F1] = 1,         [KEY_F2] = 1,
    [KEY_F3] = 1,        [KEY_F4] = 1,         [KEY_F5] = 1,
    [KEY_F6] = 1,        [KEY_F7] = 1,         [KEY_F8] = 1,
    [KEY_F9] = 1,        [KEY_F10] = 1,        [KEY_F11] = 1,
    [KEY_F12] = 1,       [KEY_PRINTSCR] = 1,   [KEY_SCROLLLOCK] = 1,
    [KEY_PAUSE] = 1,     [KEY_GRAVE] = 2,      [KEY_1] = 2,
    [KEY_2] = 2,         [KEY_3] = 2,          [KEY_4] = 2,
    [KEY_5] = 2,         [KEY_6] = 2,          [KEY_7] = 2,
    [KEY_8] = 2,         [KEY_9] = 2,          [KEY_0] = 2,
    [KEY_MINUS] = 2,     [KEY_EQUAL] = 2,      [KEY_BACKSPACE] = 3,
    [KEY_INSERT] = 3,    [KEY_HOME] = 3,       [KEY_PAGEUP] = 3,
    [KEY_TAB] = 3,       [KEY_Q] = 3,          [KEY_W] = 3,
    [KEY_E] = 3,         [KEY_R] = 3,          [KEY_T] = 3,
    [KEY_Y] = 3,         [KEY_U] = 3,          [KEY_I] = 3,
    [KEY_O] = 3,         [KEY_P] = 4,          [KEY_LBRACKET] = 4,
    [KEY_RBRACKET] = 4,  [KEY_BACKSLASH] = 4,  [KEY_DELETE] = 4,
    [KEY_END] = 4,       [KEY_PAGEDOWN] = 4,   [KEY_CAPSLOCK] = 4,
    [KEY_A] = 4,         [KEY_S] = 4,          [KEY_D] = 4,
    [KEY_F] = 4,         [KEY_G] = 5,          [KEY_H] = 5,
    [KEY_J] = 5,         [KEY_K] = 5,          [KEY_L] = 5,
    [KEY_SEMICOLON] = 5, [KEY_APOSTROPHE] = 5, [KEY_ENTER] = 5,
    [KEY_LSHIFT] = 5,    [KEY_Z] = 6,          [KEY_X] = 6,
    [KEY_C] = 6,         [KEY_V] = 6,          [KEY_B] = 6,
    [KEY_N] = 6,         [KEY_M] = 6,          [KEY_COMMA] = 6,
    [KEY_DOT] = 6,       [KEY_SLASH] = 6,      [KEY_RSHIFT] = 6,
    [KEY_UP] = 6,        [KEY_LCTRL] = 7,      [KEY_SUPER] = 7,
    [KEY_LALT] = 7,      [KEY_SPACE] = 7,      [KEY_RALT] = 7,
    [KEY_FN] = 7,        [KEY_MENU] = 7,       [KEY_RCTRL] = 7,
    [KEY_LEFT] = 7,      [KEY_DOWN] = 8,       [KEY_RIGHT] = 8,
};
#define getpackid(n) (packid[n] - 1) /* interface */

int kd_write(kd_handle_t fd, const kd_dev_t *kb) {
  ssize_t ret = write(fd, (void *)kb, KD_HID_REPORT_SIZE);
  return ret < 0 || ret != KD_HID_REPORT_SIZE;
}

static int kd_write_keypack(kd_handle_t fd, const kd_key_addr_t *addr) {
  ssize_t ret = write(fd, (void *)addr, KD_HID_KEYCODE_REPORT_SIZE);
  return ret < 0 || ret != KD_HID_KEYCODE_REPORT_SIZE;
}
kd_handle_t kd_open(char *hidraw) { return open(hidraw, O_WRONLY); }
void kd_close(kd_handle_t fd) { close(fd); }

void kd_init(kd_dev_t *kb) {
  *kb = (kd_dev_t){
      .id = KD_HID_PACK_ID,
      .code = KD_HID_ATOMIC_MODE,
      .mode_separator = KD_MODE_RIPPLE,
      .mode = KD_MODE_STATIC,
      .brightness = KD_BR_4,
      .speed = KD_SPEED_4,
  };
}

void kd_set_color(kd_dev_t *kb, uint8_t r, uint8_t g, uint8_t b) {
  kb->r = r;
  kb->g = g;
  kb->b = b;
}

int kd_write_color(kd_handle_t fd, kd_dev_t *kb, uint8_t r, uint8_t g,
                   uint8_t b) {
  kd_set_color(kb, r, g, b);
  return kd_write(fd, kb);
}

void kd_set_allrgb(kd_dev_t *kb) { kb->allrgb = KD_TRUE; }

int kd_write_allrgb(kd_handle_t fd, kd_dev_t *kb) {
  kd_set_allrgb(kb);
  return kd_write(fd, kb);
}

void kd_set_brightness(kd_dev_t *kb, uint8_t br) { kb->brightness = br; }

int kd_write_brightness(kd_handle_t fd, kd_dev_t *kb, uint8_t br) {
  kd_set_brightness(kb, br);
  return kd_write(fd, kb);
}

void kd_set_mode(kd_dev_t *kb, uint8_t mode) { kb->mode = mode; }

int kd_write_mode(kd_handle_t fd, kd_dev_t *kb, uint8_t mode) {
  kd_set_mode(kb, mode);
  return kd_write(fd, kb);
}

void kd_set_speed(kd_dev_t *kb, uint8_t speed) { kb->speed = speed; }

int kd_write_speed(kd_handle_t fd, kd_dev_t *kb, uint8_t speed) {
  kd_set_speed(kb, speed);
  return kd_write(fd, kb);
}

void kd_set_direction(kd_dev_t *kb, uint8_t d) { kb->direction = d; }

int kd_write_direction(kd_handle_t fd, kd_dev_t *kb, uint8_t d) {
  kd_set_direction(kb, d);
  return kd_write(fd, kb);
}

int kd_write_keycolor(kd_handle_t fd, const kd_rgb_t *keytab, size_t tabsize,
                      uint8_t brightness) {
  kd_dev_t kb;
  kd_key_addr_t keyaddr;
  kd_rgb_t *rgb;

  kd_init(&kb);
  kd_set_mode(&kb, KD_MODE_KEYCODE);
  kd_set_brightness(&kb, brightness);

  if (tabsize < 1 || tabsize > KD_KEY_N)
    return 1;

  for (size_t i = 0; i <= 7; i++) {
    keyaddr = (kd_key_addr_t){
        .id = KD_HID_PACK_ID,
        .code1 = KD_HID_RGB_MODE,
        .code2 = i,
        .code3 =
            (i == 7) ? KD_HID_KEYCOLOR_TERMINATE_MODE : KD_HID_KEYCOLOR_MODE,
    };
    for (size_t j = 0; j < tabsize; j++) {
      if (packid[j] != 0 && i == getpackid(j)) {
        rgb = (kd_rgb_t *)((void *)&keyaddr + key_offset[j]);
        rgb->r = keytab[j].r;
        rgb->g = keytab[j].g;
        rgb->b = keytab[j].b;
      }
    }
    if (kd_write_keypack(fd, &keyaddr) != 0) {
      return kd_send_terminate(fd);
    }
  }
  return kd_write(fd, &kb);
}

static int kd_send_terminate(kd_handle_t fd) {
  kd_key_addr_t keyaddr = {
      .id = KD_HID_PACK_ID,
      .code1 = KD_HID_RGB_MODE,
      .code3 = KD_HID_KEYCOLOR_TERMINATE_MODE,
  };
  return kd_write_keypack(fd, &keyaddr);
}
