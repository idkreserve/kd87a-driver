# kd87a-driver

Userspace HID driver for the **Dark Project KD87A mechanical keyboard**, providing RGB and lighting control via `hidraw` on POSIX-complaint systems.

This project implements a reverse-engineered proprietary HID protocol used by the keyboard firmware and exposes a simple C API for controlling lighting modes, brightness, speed, direction, and per-key RGB colors.

---

## Disclaimer
This project **is not affiliated with or endorsed by the keyboard manufacturer.**
The protocol was reverse-engineered for interoperability purposes.

Use at your own risk.

---

## Features

- Static and animated lighting modes
- Global RGB color control
- Per-key RGB configuration
- Brightness, speed and direction control
- No kernel modules required
- Pure userspace (`/dev/hidraw`)
- Designed to be embedded into other applications (GUI, CLI, daemon)

---

## Architecture

The driver is implemented as a **shared C library**:

- Low-level HID protocol handling
- No GUI dependencies
- POSIX-based I/O
- Intended to be reused by other projects

A GTK-based GUI is planned and maintained in a **separate repository**.

---

## Requirements

- POSIX-complaint system
- HIDRAW support
- Permissions to access `/dev/hidrawX`
- C compiler (C99)
- CMake ≥ 3.15

---

## Building

```sh
git clone https://github.com/idkreserve/kd87a-driver.git
cd kd87a-driver
cmake -B build
cmake --build build
``````

### Disable examples
```sh
cmake -B build -DDRIVER_ENABLE_EXAMPLES=OFF
```

---

## Usage
### Example
```c
#include "driver.h"
#include <fcntl.h>
#include <stdio.h>

int main(void) {
  kd_handle_t fd;
  kd_dev_t kd87a;

  if ((fd = kd_open("/dev/hidraw2")) < 0) {
    perror("kd_open");
    return 1;
  }
  kd_init(&kd87a);

  kd_set_color(&kd87a, 45, 184, 49);
  kd_set_mode(&kd87a, KD_MODE_STATIC);
  kd_set_brightness(&kd87a, KD_BR_4);
  kd_write(fd, &kd87a);
  kd_close(fd);

  return 0;
}
```
See the **examples/** directory for complete working programs.

---

## Permissions
Access to `hidraw` devices usually requires elevated privileges.
For development:
```sh
sudo ./example
```
Recommended solution is a custom `udev` rule.
