#include "counter/counter.h"

#include <gio/gio.h>
#include <sys/socket.h>

// Both ends run in this thread, so nothing here may wait without running the
// main loop.
static void on_ready(GObject* source, GAsyncResult* result, gpointer data)
{
    (void)source;
    *(GAsyncResult**)data = g_object_ref(result);
}

static void wait_for(GAsyncResult** result)
{
    while (!*result) {
        g_main_context_iteration(nullptr, TRUE);
    }
}

static void connect_over(int socket, const char* guid, GDBusConnectionFlags flags, GAsyncResult** result)
{
    GError* error = nullptr;
    GSocket* wrapped = g_socket_new_from_fd(socket, &error);
    g_assert_no_error(error);
    GSocketConnection* stream = g_socket_connection_factory_create_connection(wrapped);
    g_dbus_connection_new(G_IO_STREAM(stream), guid, flags, nullptr, nullptr, on_ready, (gpointer)result);
    g_object_unref(stream);
    g_object_unref(wrapped);
}

static GDBusConnection* finish_connection(GAsyncResult** result)
{
    GError* error = nullptr;
    wait_for(result);
    GDBusConnection* connection = g_dbus_connection_new_finish(*result, &error);
    g_assert_no_error(error);
    g_clear_object(result);
    return connection;
}

static gboolean add(OrgExampleCounter* proxy, gint amount, gint* total, GError** error)
{
    GAsyncResult* result = nullptr;
    org_example_counter_call_add(proxy, amount, nullptr, on_ready, (gpointer)&result);
    wait_for(&result);
    const gboolean passed = org_example_counter_call_add_finish(proxy, total, result, error);
    g_object_unref(result);
    return passed;
}

// Connects the client straight to the service, so no message bus is needed.
static void test_add(void)
{
    int sockets[2];
    g_assert_cmpint(socketpair(AF_UNIX, SOCK_STREAM, 0, sockets), ==, 0);
    char* guid = g_dbus_generate_guid();
    GAsyncResult* results[2] = {nullptr, nullptr};
    connect_over(sockets[0], guid, G_DBUS_CONNECTION_FLAGS_AUTHENTICATION_SERVER, &results[0]);
    connect_over(sockets[1], nullptr, G_DBUS_CONNECTION_FLAGS_AUTHENTICATION_CLIENT, &results[1]);
    GDBusConnection* server = finish_connection(&results[0]);
    GDBusConnection* client = finish_connection(&results[1]);
    g_free(guid);

    GError* error = nullptr;
    OrgExampleCounter* counter = counter_export(server, &error);
    g_assert_no_error(error);
    GAsyncResult* result = nullptr;
    org_example_counter_proxy_new(
        client, G_DBUS_PROXY_FLAGS_NONE, nullptr, COUNTER_PATH, nullptr, on_ready, (gpointer)&result);
    wait_for(&result);
    OrgExampleCounter* proxy = org_example_counter_proxy_new_finish(result, &error);
    g_assert_no_error(error);
    g_clear_object(&result);

    gint total = 0;
    g_assert_true(add(proxy, 40, &total, &error));
    g_assert_true(add(proxy, 2, &total, &error));
    g_assert_cmpint(total, ==, 42);
    g_assert_false(add(proxy, G_MAXINT, &total, &error));
    g_assert_error(error, G_DBUS_ERROR, G_DBUS_ERROR_INVALID_ARGS);
    g_clear_error(&error);

    // The changed property reaches the client in a signal of its own.
    while (org_example_counter_get_total(proxy) != 42) {
        g_main_context_iteration(nullptr, TRUE);
    }

    g_object_unref(proxy);
    g_object_unref(counter);
    g_object_unref(client);
    g_object_unref(server);
}

int main(int argc, char** argv)
{
    g_test_init(&argc, &argv, nullptr);
    g_test_add_func("/counter/add", test_add);
    return g_test_run();
}
