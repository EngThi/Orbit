#include "commands.h"
#include "history.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

Alias aliases[MAX_ALIASES];
int alias_count = 0;

int find_alias(const char *name) {
    for (int i = 0; i < alias_count; i++) {
        if (strcmp(aliases[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int expand_alias(char *input, char *expanded_input) {
    char temp[256];
    strcpy(temp, input);
    
    char *first_word = strtok(temp, " ");
    if (first_word != NULL) {
        int idx = find_alias(first_word);
        if (idx != -1) {
            char *remainder = input + strlen(first_word);
            while (*remainder == ' ') {
                remainder++;
            }
            if (strlen(remainder) > 0) {
                sprintf(expanded_input, "%s %s", aliases[idx].value, remainder);
            } else {
                strcpy(expanded_input, aliases[idx].value);
            }
            return 1; // Expanded!
        }
    }
    return 0; // Not expanded
}

void cmd_echo(char **args) {
    for (int i = 1; args[i] != NULL; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
}

void cmd_sum(char **args) {
    int total = 0;
    for (int i = 1; args[i] != NULL; i++) {
        total += atoi(args[i]);
    }
    printf("Resultado: %d\n", total);
}

void cmd_run(char **args) {
    if (args[1] == NULL) {
        printf("Uso: run <comando>\n");
        return;
    }

    char comando[256] = "";
    for (int i = 1; args[i] != NULL; i++) {
        strcat(comando, args[i]);
        strcat(comando, " ");
    }
    printf("Executando: %s\n", comando);
    system(comando);
}

void cmd_cd(char **args) {
    if (args[1] == NULL) {
        printf("Uso: cd <diretorio>\n");
        return;
    }

    if (chdir(args[1]) != 0) {
        printf("Erro ao mudar diretório\n");
    }
}

void cmd_history(char **args) {
    (void)args;
    FILE *f = fopen("history.txt", "r");
    if (f == NULL) {
        printf("Sem histórico\n");
        return;
    }

    char linha[256];
    int count = 1;

    while (fgets(linha, sizeof(linha), f)) {
        printf("%d: %s", count, linha);
        count++;
    }

    fclose(f);
}

void cmd_clear_history(char **args) {
    (void)args;
    limpar_historico();
    printf("Histórico limpo\n");
}

void cmd_repeat(char **args) {
    if (args[1] == NULL) {
        printf("Uso: repeat <numero>\n");
        return;
    }

    int alvo = atoi(args[1]);

    FILE *f = fopen("history.txt", "r");
    if (f == NULL) {
        printf("Erro ao abrir histórico\n");
        return;
    }

    char linha[256];
    int count = 1;
    int encontrado = 0;

    while (fgets(linha, sizeof(linha), f)) {
        if (count == alvo) {
            linha[strcspn(linha, "\n")] = '\0'; // remove \n
            printf("Executando: %s\n", linha);
            system(linha);
            encontrado = 1;
            break;
        }
        count++;
    }

    if (!encontrado) {
        printf("Linha não encontrada\n");
    }

    fclose(f);
}

void cmd_alias(char **args) {
    if (args[1] == NULL) {
        printf("Aliases registrados:\n");
        for (int i = 0; i < alias_count; i++) {
            printf("  %s -> %s\n", aliases[i].name, aliases[i].value);
        }
        return;
    }

    if (args[2] == NULL) {
        printf("Uso: alias <nome> <comando>\n");
        return;
    }

    char value[200] = "";
    for (int i = 2; args[i] != NULL; i++) {
        strcat(value, args[i]);
        if (args[i+1] != NULL) {
            strcat(value, " ");
        }
    }

    int idx = find_alias(args[1]);
    if (idx != -1) {
        strcpy(aliases[idx].value, value);
    } else if (alias_count < MAX_ALIASES) {
        strcpy(aliases[alias_count].name, args[1]);
        strcpy(aliases[alias_count].value, value);
        alias_count++;
    } else {
        printf("Limite de aliases atingido\n");
    }
}

Command commands[] = {
    {"echo", cmd_echo},
    {"sum", cmd_sum},
    {"run", cmd_run},
    {"cd", cmd_cd},
    {"history", cmd_history},
    {"clear_history", cmd_clear_history},
    {"repeat", cmd_repeat},
    {"alias", cmd_alias},
    {"help", cmd_help}
};

int total_commands = sizeof(commands) / sizeof(Command);

void cmd_help(char **args) {
    (void)args;
    printf("Comandos disponíveis:\n");

    for (int i = 0; i < total_commands; i++) {
        printf("- %s\n", commands[i].name);
    }

    printf("- exit\n");
}
