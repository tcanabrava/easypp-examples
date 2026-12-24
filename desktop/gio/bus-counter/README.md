# Counter service on D-Bus with GIO

A service keeps a total, and a client adds to it over D-Bus. Both come from
one [interface description](src/libs/counter/counter.gdbus.xml).

Install `gdbus-codegen`, the GLib development package and a C compiler. Start
the service from this directory. It needs a D-Bus session, which Linux
desktops provide.

```sh
easypp run service
```

Then use the client in another terminal.

```sh
easypp run client -- 40
easypp run client -- 2
```

[counter.h](src/libs/counter/counter.h) includes `counter.gdbus.h`. That
ending tells easypp to generate the C code for the service and the client from
`counter.gdbus.xml`.

`easypp test` connects a client straight to the service, so it needs no D-Bus
session. The [test](src/tests/counter_test.c) also covers a total that does
not fit and the signal for a changed property.
