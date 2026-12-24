#include "picture/picture.h"

#include <string.h>

static void test_solid_patterns(void)
{
    GError* error = nullptr;
    // GStreamer pads rows of three pixels, and the padding must not show.
    char* white = picture_draw("white", 3, 2, &error);
    g_assert_no_error(error);
    g_assert_cmpstr(white, ==, "@@@\n@@@\n");
    g_free(white);

    char* black = picture_draw("black", 3, 2, &error);
    g_assert_no_error(error);
    g_assert_cmpstr(black, ==, "   \n   \n");
    g_free(black);
}

static void test_ball(void)
{
    GError* error = nullptr;
    char* ball = picture_draw("ball", 64, 48, &error);
    g_assert_no_error(error);
    g_assert_cmpuint(strlen(ball), ==, (64 + 1) * 48);
    g_assert_nonnull(strchr(ball, '@'));
    g_assert_nonnull(strchr(ball, ' '));
    g_free(ball);
}

static void test_unknown_pattern(void)
{
    GError* error = nullptr;
    g_assert_null(picture_draw("no-such-pattern", 3, 2, &error));
    g_assert_error(error, G_OPTION_ERROR, G_OPTION_ERROR_BAD_VALUE);
    g_error_free(error);
}

int main(int argc, char** argv)
{
    g_test_init(&argc, &argv, nullptr);
    g_test_add_func("/picture/solid", test_solid_patterns);
    g_test_add_func("/picture/ball", test_ball);
    g_test_add_func("/picture/unknown", test_unknown_pattern);
    return g_test_run();
}
