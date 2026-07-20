#include "commands.h"
#include "history.h"
#include "system_utils.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

Alias aliases[MAX_ALIASES];
int alias_count = 0;

void get_alias_filepath(char *path, size_t size) {
    char orbit_dir[1024];
    get_orbit_dir(orbit_dir, sizeof(orbit_dir));
    snprintf(path, size, "%s/aliases.txt", orbit_dir);
}

void load_aliases(void) {
    char filepath[1024];
    get_alias_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "r");
    if (f == NULL) return;

    char line[320];
    alias_count = 0;
    while (fgets(line, sizeof(line), f) && alias_count < MAX_ALIASES) {
        line[strcspn(line, "\r\n")] = '\0';
        char *eq = strchr(line, '=');
        if (eq != NULL) {
            *eq = '\0';
            snprintf(aliases[alias_count].name, sizeof(aliases[alias_count].name), "%.63s", line);
            snprintf(aliases[alias_count].value, sizeof(aliases[alias_count].value), "%.255s", eq + 1);
            alias_count++;
        }
    }
    fclose(f);
}

void save_aliases(void) {
    char filepath[1024];
    get_alias_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "w");
    if (f == NULL) return;

    for (int i = 0; i < alias_count; i++) {
        fprintf(f, "%s=%s\n", aliases[i].name, aliases[i].value);
    }
    fclose(f);
}

int find_alias(const char *name) {
    if (name == NULL) return -1;
    for (int i = 0; i < alias_count; i++) {
        if (strcmp(aliases[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

int expand_alias(const char *input, char *expanded_input, size_t max_len) {
    if (input == NULL || expanded_input == NULL) return 0;

    char temp[MAX_INPUT];
    snprintf(temp, sizeof(temp), "%s", input);

    char *first_word = strtok(temp, " \t");
    if (first_word != NULL) {
        int idx = find_alias(first_word);
        if (idx != -1) {
            const char *remainder = input + strlen(first_word);
            while (*remainder == ' ' || *remainder == '\t') {
                remainder++;
            }
            if (strlen(remainder) > 0) {
                snprintf(expanded_input, max_len, "%s %s", aliases[idx].value, remainder);
            } else {
                snprintf(expanded_input, max_len, "%s", aliases[idx].value);
            }
            return 1;
        }
    }
    return 0;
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
    printf("Result: %d\n", total);
}

void cmd_run(char **args) {
    if (args[1] == NULL) {
        printf("Usage: run <command>\n");
        return;
    }
    execute_external(&args[1]);
}

void cmd_cd(char **args) {
    if (args[1] == NULL) {
        const char *home = getenv("HOME");
#ifdef _WIN32
        if (home == NULL) {
            home = getenv("USERPROFILE");
        }
#endif
        if (home != NULL) {
            chdir(home);
        } else {
            printf("Usage: cd <directory>\n");
        }
        return;
    }

    if (chdir(args[1]) != 0) {
        perror("Orbit: cd failed");
    }
}

void cmd_history(char **args) {
    (void)args;
    char filepath[1024];
    get_history_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "r");
    if (f == NULL) {
        printf("No history found.\n");
        return;
    }

    char line[MAX_INPUT];
    int count = 1;
    while (fgets(line, sizeof(line), f)) {
        printf("%d: %s", count, line);
        count++;
    }
    fclose(f);
}

void cmd_clear_history(char **args) {
    (void)args;
    limpar_historico();
    printf("History cleared.\n");
}

void cmd_repeat(char **args) {
    if (args[1] == NULL) {
        printf("Usage: repeat <line_number>\n");
        return;
    }

    int target = atoi(args[1]);
    char filepath[1024];
    get_history_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "r");
    if (f == NULL) {
        printf("Error opening history file.\n");
        return;
    }

    char line[MAX_INPUT];
    int count = 1;
    int found = 0;

    while (fgets(line, sizeof(line), f)) {
        if (count == target) {
            line[strcspn(line, "\r\n")] = '\0';
            printf("Executing: %s\n", line);

            char *repeat_args[MAX_ARGS];
            char temp_line[MAX_INPUT];
            snprintf(temp_line, sizeof(temp_line), "%s", line);
            parse_input(temp_line, repeat_args);

            if (repeat_args[0] != NULL) {
                int is_builtin = 0;
                for (int i = 0; i < total_commands; i++) {
                    if (strcmp(repeat_args[0], commands[i].name) == 0) {
                        commands[i].func(repeat_args);
                        is_builtin = 1;
                        break;
                    }
                }
                if (!is_builtin && strcmp(repeat_args[0], "exit") != 0) {
                    execute_external(repeat_args);
                }
            }
            found = 1;
            break;
        }
        count++;
    }

    if (!found) {
        printf("Line %d not found in history.\n", target);
    }
    fclose(f);
}

void cmd_alias(char **args) {
    if (args[1] == NULL) {
        printf("Registered aliases:\n");
        for (int i = 0; i < alias_count; i++) {
            printf("  %s = %s\n", aliases[i].name, aliases[i].value);
        }
        return;
    }

    if (args[2] == NULL) {
        printf("Usage: alias <name> <command>\n");
        return;
    }

    char value[256] = "";
    for (int i = 2; args[i] != NULL; i++) {
        strcat(value, args[i]);
        if (args[i + 1] != NULL) {
            strcat(value, " ");
        }
    }

    int idx = find_alias(args[1]);
    if (idx != -1) {
        snprintf(aliases[idx].value, sizeof(aliases[idx].value), "%s", value);
    } else if (alias_count < MAX_ALIASES) {
        snprintf(aliases[alias_count].name, sizeof(aliases[alias_count].name), "%s", args[1]);
        snprintf(aliases[alias_count].value, sizeof(aliases[alias_count].value), "%s", value);
        alias_count++;
    } else {
        printf("Alias limit reached.\n");
    }
    save_aliases();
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
    printf("Available commands:\n");
    for (int i = 0; i < total_commands; i++) {
        printf("  - %s\n", commands[i].name);
    }
    printf("  - exit\n");
    printf("\nNote: Any Linux command in your $PATH (e.g. ls, pwd, cat, git) can be run directly!\n");
}
