#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "history.h"
#include "commands.h"
#include "system_utils.h"

int main() {
    load_aliases();

    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1) {
        print_prompt();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nExiting...\n");
            break;
        }

        char original[MAX_INPUT];
        snprintf(original, sizeof(original), "%s", input);

        input[strcspn(input, "\r\n")] = '\0';
        original[strcspn(original, "\r\n")] = '\0';

        if (strlen(original) > 0) {
            salvar_historico(original);
        }

        if (strlen(input) == 0) {
            continue;
        }

        char expanded[MAX_INPUT];
        if (expand_alias(input, expanded, sizeof(expanded))) {
            snprintf(input, sizeof(input), "%s", expanded);
        }

        parse_input(input, args);

        if (args[0] == NULL) continue;

        if (strcmp(args[0], "exit") == 0) {
            printf("Exiting...\n");
            break;
        }

        int is_builtin = 0;
        for (int i = 0; i < total_commands; i++) {
            if (strcmp(args[0], commands[i].name) == 0) {
                commands[i].func(args);
                is_builtin = 1;
                break;
            }
        }

        if (!is_builtin) {
            execute_external(args);
        }
    }

    return 0;
}
