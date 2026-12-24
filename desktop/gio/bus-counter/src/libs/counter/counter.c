#include "counter/counter.h"

static gboolean on_add(OrgExampleCounter* counter, GDBusMethodInvocation* call, gint amount, gpointer data)
{
    (void)data;
    const gint64 total = (gint64)org_example_counter_get_total(counter) + amount;
    if (total < G_MININT || total > G_MAXINT) {
        g_dbus_method_invocation_return_error_literal(
            call, G_DBUS_ERROR, G_DBUS_ERROR_INVALID_ARGS, "the total would not fit");
        return TRUE;
    }
    org_example_counter_set_total(counter, (gint)total);
    org_example_counter_complete_add(counter, call, (gint)total);
    return TRUE;
}

OrgExampleCounter* counter_export(GDBusConnection* connection, GError** error)
{
    OrgExampleCounter* counter = org_example_counter_skeleton_new();
    g_signal_connect(counter, "handle-add", G_CALLBACK(on_add), nullptr);
    if (!g_dbus_interface_skeleton_export(G_DBUS_INTERFACE_SKELETON(counter), connection, COUNTER_PATH, error)) {
        g_clear_object(&counter);
    }
    return counter;
}
