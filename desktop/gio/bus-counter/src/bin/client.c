#include "counter/counter.h"

#include <stdio.h>

int main(int argc, char** argv)
{
    gint64 amount = 0;
    if (argc != 2 || !g_ascii_string_to_signed(argv[1], 10, G_MININT, G_MAXINT, &amount, nullptr)) {
        g_printerr("usage: client AMOUNT\n");
        return 2;
    }

    GError* error = nullptr;
    gint total = 0;
    OrgExampleCounter* counter = org_example_counter_proxy_new_for_bus_sync(
        G_BUS_TYPE_SESSION, G_DBUS_PROXY_FLAGS_NONE, COUNTER_NAME, COUNTER_PATH, nullptr, &error);
    if (counter) {
        org_example_counter_call_add_sync(counter, (gint)amount, &total, nullptr, &error);
        g_object_unref(counter);
    }
    if (error) {
        g_dbus_error_strip_remote_error(error);
        g_printerr("client: %s\n", error->message);
        g_error_free(error);
        return 1;
    }
    printf("total %d\n", total);
    return 0;
}
