#ifndef COMMANDS_H
#define COMMANDS_H

#include <stddef.h>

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

#define MAX_ALIASES 50
typedef struct {
    char name[64];
    char value[256];
} Alias;

extern Alias aliases[];
extern int alias_count;

int find_alias(const char *name);
int expand_alias(const char *input, char *expanded_input, size_t max_len);
void load_aliases(void);
void save_aliases(void);

#endif
