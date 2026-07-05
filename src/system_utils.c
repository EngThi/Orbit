#include "system_utils.h"
#include <stdio.h>
#include <unistd.h>

void print_prompt() {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("[Orbit][%s] > ", cwd);
    } else {
        printf("[Orbit] > ");
    }
    fflush(stdout);
}
