#include "picture/picture.h"

#include <stdio.h>

int main(int argc, char** argv)
{
    GError* error = nullptr;
    char* text = picture_draw(argc > 1 ? argv[1] : "smpte", 64, 24, &error);
    if (!text) {
        g_printerr("text-video: %s\n", error->message);
        g_error_free(error);
        return 1;
    }
    fputs(text, stdout);
    g_free(text);
    return 0;
}
