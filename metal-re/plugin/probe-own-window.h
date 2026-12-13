// SPDX-License-Identifier: MIT
#include <CoreGraphics/CoreGraphics.h>
#include <stdbool.h>

// Returns an opaque or premultiplied sRGB RGBA8 image of the caller's window.
bool IGGTCaptureOwnWindow(CGWindowID number, size_t width, size_t height, uint8_t *rgba);
