#!/usr/bin/bash

# If executable is running, don't overwrite it
if ! pgrep -f hot-reload-example > /dev/null ; then
  # -Wl,-rpath="\$ORIGIN" - Search DSO in the same folder where the executable is located
  # -ldl - Link against libdl (must come after main.c)
  gcc -g -Wl,-rpath="\$ORIGIN" -o hot-reload-example main.c -ldl
fi

# -fvisibility=hidden - Don't export any symbol by default
# -fPIC -shared - Produce a DSO instead of an executable
gcc -g -fvisibility=hidden -fPIC -shared -o app.so app.c
