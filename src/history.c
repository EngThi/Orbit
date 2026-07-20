#include "history.h"
#include "system_utils.h"
#include <stdio.h>
#include <string.h>

void get_history_filepath(char *path, size_t size) {
    char orbit_dir[1024];
    get_orbit_dir(orbit_dir, sizeof(orbit_dir));
    snprintf(path, size, "%s/history.txt", orbit_dir);
}

void salvar_historico(const char *input) {
    if (input == NULL || strlen(input) == 0) return;

    char filepath[1024];
    get_history_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "a");
    if (f != NULL) {
        fprintf(f, "%s\n", input);
        fclose(f);
    }
}

void limpar_historico(void) {
    char filepath[1024];
    get_history_filepath(filepath, sizeof(filepath));

    FILE *f = fopen(filepath, "w");
    if (f != NULL) {
        fclose(f);
    }
}
