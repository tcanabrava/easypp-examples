#include "picture/picture.h"

#include <gst/app/gstappsink.h>
#include <gst/video/video.h>

// From dark to light. The test patterns use 16 for black and 235 for white.
static const char SHADES[] = " .:-=+*#%@";
enum { BLACK = 16, WHITE = 235, LIGHTEST = sizeof SHADES - 2 };

static gboolean set_pattern(GstElement* source, const char* name, GError** error)
{
    GParamSpec* property = g_object_class_find_property(G_OBJECT_GET_CLASS(source), "pattern");
    GEnumClass* patterns = g_type_class_ref(G_PARAM_SPEC_VALUE_TYPE(property));
    const GEnumValue* pattern = g_enum_get_value_by_nick(patterns, name);
    if (pattern) {
        g_object_set(source, "pattern", pattern->value, nullptr);
    } else {
        g_set_error(error, G_OPTION_ERROR, G_OPTION_ERROR_BAD_VALUE, "unknown pattern '%s'", name);
    }
    g_type_class_unref(patterns);
    return pattern != nullptr;
}

static char* draw_sample(GstSample* sample)
{
    GstVideoInfo info;
    GstVideoFrame frame;
    if (!gst_video_info_from_caps(&info, gst_sample_get_caps(sample))
        || !gst_video_frame_map(&frame, &info, gst_sample_get_buffer(sample), GST_MAP_READ)) {
        return nullptr;
    }
    GString* text = g_string_new(nullptr);
    for (int row = 0; row < GST_VIDEO_FRAME_HEIGHT(&frame); ++row) {
        // GStreamer may pad each row, so step by the stride and not the width.
        const guint8* pixels = GST_VIDEO_FRAME_PLANE_DATA(&frame, 0);
        pixels += (gsize)row * (gsize)GST_VIDEO_FRAME_PLANE_STRIDE(&frame, 0);
        for (int column = 0; column < GST_VIDEO_FRAME_WIDTH(&frame); ++column) {
            const int light = CLAMP(pixels[column], BLACK, WHITE) - BLACK;
            g_string_append_c(text, SHADES[light * LIGHTEST / (WHITE - BLACK)]);
        }
        g_string_append_c(text, '\n');
    }
    gst_video_frame_unmap(&frame);
    return g_string_free(text, FALSE);
}

static char* draw_pipeline(GstElement* pipeline, const char* pattern, int width, int height, GError** error)
{
    GstElement* source = gst_bin_get_by_name(GST_BIN(pipeline), "source");
    const gboolean known = set_pattern(source, pattern, error);
    gst_object_unref(source);
    if (!known) {
        return nullptr;
    }

    GstElement* sink = gst_bin_get_by_name(GST_BIN(pipeline), "sink");
    GstCaps* caps = gst_caps_new_simple("video/x-raw", "format", G_TYPE_STRING, "GRAY8", "width", G_TYPE_INT, width,
        "height", G_TYPE_INT, height, nullptr);
    gst_app_sink_set_caps(GST_APP_SINK(sink), caps);
    gst_caps_unref(caps);

    gst_element_set_state(pipeline, GST_STATE_PLAYING);
    GstSample* sample = gst_app_sink_try_pull_sample(GST_APP_SINK(sink), 10 * GST_SECOND);
    char* text = nullptr;
    if (sample) {
        text = draw_sample(sample);
        gst_sample_unref(sample);
    }
    if (!text) {
        g_set_error(error, GST_STREAM_ERROR, GST_STREAM_ERROR_FAILED, "no frame of %d by %d pixels", width, height);
    }
    gst_element_set_state(pipeline, GST_STATE_NULL);
    gst_object_unref(sink);
    return text;
}

char* picture_draw(const char* pattern, int width, int height, GError** error)
{
    if (!gst_init_check(nullptr, nullptr, error)) {
        return nullptr;
    }
    // The patterns have details of fixed size, so draw them large and then scale.
    GstElement* pipeline = gst_parse_launch_full("videotestsrc name=source num-buffers=1 ! "
                                                 "video/x-raw,width=320,height=240 ! videoconvert ! "
                                                 "videoscale add-borders=false ! appsink name=sink",
        nullptr, GST_PARSE_FLAG_FATAL_ERRORS, error);
    if (!pipeline) {
        return nullptr;
    }
    char* text = draw_pipeline(pipeline, pattern, width, height, error);
    gst_object_unref(pipeline);
    return text;
}
