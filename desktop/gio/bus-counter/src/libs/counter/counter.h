#pragma once

#include "counter.gdbus.h"

#define COUNTER_NAME "org.example.Counter"
#define COUNTER_PATH "/org/example/Counter"

// Creates a counter and offers it on the connection. Release it with
// g_object_unref. Returns null and sets the error if the path is taken.
OrgExampleCounter* counter_export(GDBusConnection* connection, GError** error);
