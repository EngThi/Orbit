#ifndef COMMANDS_H
#define COMMANDS_H

typedef struct {
    char *name;
    void (*func)(char **args);
} Command;

extern Command commands[];
extern int total_commands;

void cmd_echo(char **args);
void cmd_sum(char **args);
void cmd_run(char **args);
void cmd_cd(char **args);
void cmd_history(char **args);
void cmd_clear_history(char **args);
void cmd_repeat(char **args);
void cmd_help(char **args);
void cmd_alias(char **args);

// Alias management
#define MAX_ALIASES 50
typedef struct {
    char name[50];
    char value[200];
} Alias;

extern Alias aliases[];
extern int alias_count;

int find_alias(const char *name);
int expand_alias(char *input, char *expanded_input);

#endif
