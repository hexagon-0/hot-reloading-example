#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <dlfcn.h>

#define LINE_BUFFER_LENGTH 128

static char line_buffer[LINE_BUFFER_LENGTH];

static char const dl_path[] = "app.so";

static void *dl;
static void (*app_init)(void **memory);
static void (*app_prompt)(void *memory);
static bool (*app_process)(void *memory, size_t cmd_line_length, char const cmd_line[cmd_line_length]);
static void *app_memory;

bool reload() {
    if (dl) dlclose(dl);
    app_init = NULL;
    app_prompt = NULL;
    app_process = NULL;
    dl = dlopen(dl_path, RTLD_NOW);
    if (dl == NULL) return false;

    app_init = dlsym(dl, "app_init");
    if (!app_init) goto failure_get_init_fn;

    app_prompt = dlsym(dl, "app_prompt");
    if (!app_prompt) goto failure_get_prompt_fn;

    app_process = dlsym(dl, "app_process");
    if (!app_process) goto failure_get_process_fn;

    return true;

failure_get_process_fn:
    app_prompt = NULL;

failure_get_prompt_fn:
    app_init = NULL;

failure_get_init_fn:
    dlclose(dl);

    return false;
}

int main(int argc, char const *argv[argc + 1]) {
    if (!reload()) {
        fputs("Failed to load app library.\n", stderr);
        return -1;
    }
    app_init(&app_memory);

    bool running = true;
    while (running) {
        fputs("-----------\nr to reload\n-----------\n", stdout);
        app_prompt(app_memory);

        {
            char *c = line_buffer;
            size_t i = 0;
            while ((*c = fgetc(stdin)) != '\n' && i++ < LINE_BUFFER_LENGTH) ++c;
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

        running = app_process(app_memory, LINE_BUFFER_LENGTH, line_buffer);
    }

    return 0;
}
