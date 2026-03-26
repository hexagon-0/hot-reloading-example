#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define export __attribute__((visibility("default")))

export void app_prompt(void) {
    fputs("q to quit\n> ", stdout);
}

export bool app_process(size_t cmd_line_length, char const cmd_line[cmd_line_length]) {
    if (strncmp("q", cmd_line, cmd_line_length) == 0) {
        return false;
    }

    return true;
}
