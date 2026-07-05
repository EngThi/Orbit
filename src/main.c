#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"
#include "history.h"
#include "commands.h"
#include "system_utils.h"

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1) {
        print_prompt();

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        // copia original para histórico
        char original[MAX_INPUT];
        strcpy(original, input);

        // remove \n e \r
        input[strcspn(input, "\r\n")] = '\0';
        original[strcspn(original, "\r\n")] = '\0';

        // salva histórico
        if (strlen(original) > 0) {
            salvar_historico(original);
        }

        if (strlen(input) == 0) {
            continue;
        }

        // Expand alias
        char expanded[MAX_INPUT];
        if (expand_alias(input, expanded)) {
            strcpy(input, expanded);
        }

        // parse
        parse_input(input, args);

        if (args[0] == NULL) continue;

        // exit separado (mais simples)
        if (strcmp(args[0], "exit") == 0) {
            printf("Saindo...\n");
            break;
        }

        // dispatcher
        int encontrado = 0;
        for (int i = 0; i < total_commands; i++) {
            if (strcmp(args[0], commands[i].name) == 0) {
                commands[i].func(args);
                encontrado = 1;
                break;
            }
        }

        if (!encontrado) {
            printf("Comando desconhecido\n");
        }
    }

    return 0;
}
