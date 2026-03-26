#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <dlfcn.h>

#define carray_length(a) (sizeof(a) / sizeof(a[0]))
#define cstring_length(a) (sizeof(a) - 1)

#define LINE_BUFFER_LENGTH 128

static char line_buffer[LINE_BUFFER_LENGTH];

static char const dl_path[] = "app.so";

static void *dl;
static void (*app_prompt)(void);
static bool (*app_process)(size_t cmd_line_length, char const cmd_line[cmd_line_length]);

bool reload() {
    if (dl) dlclose(dl);
    app_prompt = NULL;
    app_process = NULL;
    dl = dlopen(dl_path, RTLD_NOW);
    if (dl == NULL) return false;

    app_prompt = dlsym(dl, "app_prompt");
    if (!app_prompt) goto failure_get_prompt_fn;

    app_process = dlsym(dl, "app_process");
    if (!app_process) goto failure_get_process_fn;

    return true;

failure_get_process_fn:
    app_prompt = NULL;

failure_get_prompt_fn:
    dlclose(dl);

    return false;
}

int main(int argc, char const *argv[argc + 1]) {
    if (!reload()) {
        fputs("Failed to load app library.\n", stderr);
        return -1;
    }

    bool running = true;
    while (running) {
        fputs("r to reload\n", stdout);
        app_prompt();

        {
            char *c = line_buffer;
            while ((*c = fgetc(stdin)) != '\n') ++c;
            *c = '\0';
        }

        int cmp_result = strncmp("r", line_buffer, LINE_BUFFER_LENGTH);
        if (cmp_result == 0) {
            if (!reload()) {
                fputs("Failed to reload app library.\n", stderr);
                return -1;
            }
            continue;
        }

        running = app_process(LINE_BUFFER_LENGTH, line_buffer);
    }

    return 0;
}
