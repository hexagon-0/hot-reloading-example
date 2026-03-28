#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <sys/mman.h>

#define carray_length(a) (sizeof(a) / sizeof(a[0]))
#define cstring_length(a) (sizeof(a) - 1)

enum Menu {
    MAIN,
    SET_VALUE,
};

struct AppMemory {
    enum Menu menu;
    int values[10];
};

#define export __attribute__((visibility("default")))

export void app_init(void **memory) {
    *memory = mmap(NULL, sizeof(struct AppMemory), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
}

export void app_prompt(void *memory) {
    struct AppMemory *app_memory = (struct AppMemory *)memory;

    switch (app_memory->menu) {
    case MAIN:
        fputs("l to list values\n"
              "s to set a value\n"
              "q to quit\n> ", stdout);
        break;
    case SET_VALUE:
        fprintf(stdout, "Enter [index 0-%lu] [value]: ", carray_length(app_memory->values) - 1);
        break;
    };
}

export bool app_process(void *memory, size_t cmd_line_length, char const cmd_line[cmd_line_length]) {
    struct AppMemory *app_memory = (struct AppMemory *)memory;

    switch (app_memory->menu) {
    case MAIN:
        if (strncmp("l", cmd_line, cmd_line_length) == 0) {
            fputs("index\tvalue\n", stdout);
            for (int i = 0; i < carray_length(app_memory->values); ++i) {
                fprintf(stdout, "%d\t%d\n", i, app_memory->values[i]);
            }
        }

        else if (strncmp("s", cmd_line, cmd_line_length) == 0) {
            app_memory->menu = SET_VALUE;
        }

        else if (strncmp("q", cmd_line, cmd_line_length) == 0) {
            return false;
        }

        break;

    case SET_VALUE: {
            size_t index;
            int value;
            int assigned = sscanf(cmd_line, "%lu %d", &index, &value);

            if (assigned < 2) {
                fputs("Incorrect input format.\n", stdout);
            }

            else if (index < 0 || index >= carray_length(app_memory->values)) {
                fputs("Invalid index.\n", stdout);
            }

            else {
                app_memory->values[index] = value;
                app_memory->menu = MAIN;
            }
        } break;
    }

    return true;
}
