#!/usr/bin/bash
if ! pgrep -f hot-reload-example > /dev/null ; then
  gcc -g -Wl,-rpath="\$ORIGIN" -o hot-reload-example main.c -ldl
fi
gcc -g -fvisibility=hidden -fPIC -shared -o app.so app.c
