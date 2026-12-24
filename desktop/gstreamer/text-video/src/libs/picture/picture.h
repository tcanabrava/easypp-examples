#pragma once

#include <glib.h>

// Draws one frame of a GStreamer test pattern, such as "ball", with a
// character for each pixel and a line break after each row. The caller frees
// the text. Returns null and sets the error if there is no frame.
char* picture_draw(const char* pattern, int width, int height, GError** error);
