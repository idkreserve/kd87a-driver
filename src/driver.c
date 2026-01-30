#include "driver.h"
#include <stdio.h>
#include <unistd.h>

#define KD_KEY_N 87 /* TKL Keyboard */
#define KD_HID_KEYCODE_REPORT_SIZE 91

typedef struct {
  uint8_t id;
  uint8_t code1;
  uint8_t pad1[2];
  uint8_t code2;
  uint8_t code3;
  kd_rgb_t key_1;
  kd_rgb_t key_2; /* check if empty */
  kd_rgb_t key_3;
  kd_rgb_t key_4;
  kd_rgb_t key_5;
  kd_rgb_t key_6;
  uint8_t addr19;
  uint8_t addr20;
  uint8_t addr21;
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
  uint8_t pad[31];
} kd_key_addr_t;

_Static_assert(sizeof(kd_key_addr_t) == KD_HID_KEYCODE_REPORT_SIZE,
               "kd_key_addr_t must be 91 bytes");

static int kd_write_keypack(int fd, const kd_key_addr_t *addr);
static int kd_send_terminate(int fd);

static const size_t key_offset[87 * sizeof(kd_rgb_t)] = {
    [KEY_ESC] = offsetof(kd_key_addr_t, key_1),
    [KEY_F1] = offsetof(kd_key_addr_t, key_3),
    [KEY_F2] = offsetof(kd_key_addr_t, key_4),
    [KEY_F3] = offsetof(kd_key_addr_t, key_5),
    [KEY_F4] = offsetof(kd_key_addr_t, key_6),
    [KEY_F5] = offsetof(kd_key_addr_t, key_7),
    [KEY_F6] = offsetof(kd_key_addr_t, key_8),
    [KEY_F7] = offsetof(kd_key_addr_t, key_9),
    [KEY_F8] = offsetof(kd_key_addr_t, key_10),
    [KEY_F9] = offsetof(kd_key_addr_t, key_11),
    [KEY_F10] = offsetof(kd_key_addr_t, key_12),
    [KEY_F11] = offsetof(kd_key_addr_t, key_13),
    [KEY_F12] = offsetof(kd_key_addr_t, key_14),
    [KEY_PRINTSCR] = offsetof(kd_key_addr_t, key_15),
    [KEY_SCROLLLOCK] = offsetof(kd_key_addr_t, key_16),
    [KEY_PAUSE] = offsetof(kd_key_addr_t, key_17),
    [KEY_GRAVE] = offsetof(kd_key_addr_t, key_5),
    [KEY_Z] = offsetof(kd_key_addr_t, key_1),
};

/* increment values to distinguish 0 from undefined */
static const uint8_t packid[] = {
    [KEY_ESC] = 1,   [KEY_F1] = 1,       [KEY_F2] = 1,         [KEY_F3] = 1,
    [KEY_F4] = 1,    [KEY_F5] = 1,       [KEY_F6] = 1,         [KEY_F7] = 1,
    [KEY_F8] = 1,    [KEY_F9] = 1,       [KEY_F10] = 1,        [KEY_F11] = 1,
    [KEY_F12] = 1,   [KEY_PRINTSCR] = 1, [KEY_SCROLLLOCK] = 1, [KEY_PAUSE] = 1,
    [KEY_GRAVE] = 2, [KEY_Z] = 6,
};
#define getpackid(n) (packid[n] - 1) /* interface */

int kd_write(int fd, const kd_dev_t *kb) {
  ssize_t ret = write(fd, (void *)kb, KD_HID_REPORT_SIZE);
  return ret < 0 || ret != KD_HID_REPORT_SIZE;
}

static int kd_write_keypack(int fd, const kd_key_addr_t *addr) {
  ssize_t ret = write(fd, (void *)addr, KD_HID_KEYCODE_REPORT_SIZE);
  return ret < 0 || ret != KD_HID_KEYCODE_REPORT_SIZE;
}

void kd_init(kd_dev_t *kb) {
  *kb = (kd_dev_t){
      .id = 0x01,
      .code = 0x07,
      .mode_separator = 0x0e,
      .mode = 0x00,
      .brightness = KD_BR_4,
      .speed = 0x03,
  };
}

void kd_set_color(kd_dev_t *kb, uint8_t r, uint8_t g, uint8_t b) {
  kb->r = r;
  kb->g = g;
  kb->b = b;
}

int kd_write_color(int fd, kd_dev_t *kb, uint8_t r, uint8_t g, uint8_t b) {
  kd_set_color(kb, r, g, b);
  return kd_write(fd, kb);
}

void kd_set_allrgb(kd_dev_t *kb) { kb->allrgb = 0x01; }

int kd_write_allrgb(int fd, kd_dev_t *kb) {
  kd_set_allrgb(kb);
  return kd_write(fd, kb);
}

void kd_set_brightness(kd_dev_t *kb, uint8_t br) { kb->brightness = br; }

int kd_write_brightness(int fd, kd_dev_t *kb, uint8_t br) {
  kd_set_brightness(kb, br);
  return kd_write(fd, kb);
}

void kd_set_mode(kd_dev_t *kb, uint8_t mode) { kb->mode = mode; }

int kd_write_mode(int fd, kd_dev_t *kb, uint8_t mode) {
  kd_set_mode(kb, mode);
  return kd_write(fd, kb);
}

void kd_set_speed(kd_dev_t *kb, uint8_t speed) { kb->speed = speed; }

int kd_write_speed(int fd, kd_dev_t *kb, uint8_t speed) {
  kd_set_speed(kb, speed);
  return kd_write(fd, kb);
}

void kd_set_direction(kd_dev_t *kb, uint8_t d) { kb->direction = d; }

int kd_write_direction(int fd, kd_dev_t *kb, uint8_t d) {
  kd_set_direction(kb, d);
  return kd_write(fd, kb);
}

int kd_write_keycolor(int fd, const kd_rgb_t *keytab, size_t tabsize,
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
        .id = 0x01,
        .code1 = 0x09,
        .code2 = i,
        .code3 = (i == 7) ? 0x12 : 0x36,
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
      /* idk how to handle this error correctly, just interrupt */
      return kd_send_terminate(fd);
    }
  }
  if (kd_send_terminate(fd) != 0)
    return 1;
  return kd_write(fd, &kb);
}

static int kd_send_terminate(int fd) {
  kd_key_addr_t keyaddr = {
      .id = 0x01,
      .code1 = 0x09,
      .code3 = 0x12,
  };
  return kd_write_keypack(fd, &keyaddr);
}
