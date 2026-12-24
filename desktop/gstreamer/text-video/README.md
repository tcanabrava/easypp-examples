# Test patterns as text with GStreamer

This example asks [GStreamer](https://gstreamer.freedesktop.org/) for one
frame of video and prints it with a character for each pixel. It needs no
camera, screen or media file.

Install the development packages of GStreamer and its base plugins, the base
plugins themselves and a C compiler. Then run these commands from this
directory.

```sh
easypp run
easypp run -- ball
easypp test
```

`gst-inspect-1.0 videotestsrc` lists the other patterns.

[picture.c](src/libs/picture/picture.c) includes `<gst/app/gstappsink.h>` and
`<gst/video/video.h>`. All parts of GStreamer share one include folder, but
each part is a library of its own. Easypp finds the right ones from the
functions in the headers, so the project needs no configuration.

The library keeps GStreamer out of [picture.h](src/libs/picture/picture.h).
The [test](src/tests/picture_test.c) also covers a row width that GStreamer
pads, and an unknown pattern.
