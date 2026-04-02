# POSIX Hot-Reloading Example

A dead-simple console application showcasing hot-reloading with POSIX
functions. Tested with GCC, should work with Clang. Build and run with:

```bash
./build.sh
./hot-reload-example
```

## Architecture

The sample consists of an executable `hot-reload-example` created from `main.c`
and a DSO (dynamic shared object) created from `app.c`.

`main.c` handles a prompt-input loop, calling into the DSO for application
logic.

The functions for handling DSOs are provided by your system in `dlfcn.h` and
`libdl`:

- `dlopen`: load DSO, or get reference to it if already loaded
- `dlsym`: get pointer to a symbol (functions in our case) exported by the DSO
- `dlclose`: decrease reference count so the DSO may be unloaded if no process
is using it

## Porting to Windows

The Win32 API provides equivalent functionality:

- `dlopen` -> `LoadLibrary`
- `dlsym` -> `GetProcAddress` (loads functions only)
- `dlclose` -> `FreeLibrary`

## Caveats

Hot-reloading is limited to logic (functions/instructions). Do not attempt to
change the layout of your data structures; it would risk corruption since the
memory stays the same between reloads. Implementing correct conversion between
layouts is not trivial, and would probably require some form of runtime
reflection.

Your compiler may not be able to overwrite a DSO that is in use; in this case,
your `main.c` should make a copy of it and load that instead of the original.

If you're emitting .pdb debug info files (on Windows), this becomes a bit more
complicated because your debugger will try to reference this file by the name
assigned to it by the compiler, ruling out the possibility of making a copy.
Instead, you should produce a .pdb with a different name each time you build
(e.g. using a counter).
