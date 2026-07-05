#include "parser.h"
#include <string.h>

int parse_input(char *input, char **args) {
    int i = 0;

    args[i] = strtok(input, " ");
    while (args[i] != NULL && i < MAX_ARGS - 1) {
        i++;
        args[i] = strtok(NULL, " ");
    }
    args[i] = NULL;

    return i; // número de argumentos
}
