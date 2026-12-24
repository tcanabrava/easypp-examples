#include "counter/counter.h"

#include <stdio.h>

typedef struct {
    GMainLoop* loop;
    OrgExampleCounter* counter;
    int status;
} Service;

static void stop(Service* service, const char* reason)
{
    g_printerr("service: %s\n", reason);
    service->status = 1;
    g_main_loop_quit(service->loop);
}

static void on_bus(GDBusConnection* connection, const char* name, gpointer data)
{
    (void)name;
    Service* service = data;
    GError* error = nullptr;
    service->counter = counter_export(connection, &error);
    if (!service->counter) {
        stop(service, error->message);
        g_error_free(error);
    }
}

static void on_name(GDBusConnection* connection, const char* name, gpointer data)
{
    (void)connection;
    (void)data;
    printf("%s is ready\n", name);
    fflush(stdout);
}

static void on_name_lost(GDBusConnection* connection, const char* name, gpointer data)
{
    (void)name;
    stop(data, connection ? "another service has the name" : "no connection to the session bus");
}

int main(void)
{
    Service service = {.loop = g_main_loop_new(nullptr, FALSE)};
    const guint owner = g_bus_own_name(G_BUS_TYPE_SESSION, COUNTER_NAME, G_BUS_NAME_OWNER_FLAGS_NONE, on_bus, on_name,
        on_name_lost, &service, nullptr);
    g_main_loop_run(service.loop);
    g_bus_unown_name(owner);
    g_clear_object(&service.counter);
    g_main_loop_unref(service.loop);
    return service.status;
}
