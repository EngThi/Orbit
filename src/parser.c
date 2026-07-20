#include "parser.h"
#include <string.h>

int parse_input(char *input, char **args) {
    if (input == NULL || args == NULL) return 0;

    int i = 0;
    char *token = strtok(input, " \t");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t");
    }
    args[i] = NULL;

    return i;
}
