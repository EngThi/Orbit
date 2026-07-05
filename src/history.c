#include "history.h"
#include <stdio.h>

void salvar_historico(char *input) {
    FILE *f = fopen("history.txt", "a");
    if (f != NULL) {
        fprintf(f, "%s\n", input);
        fclose(f);
    }
}

void limpar_historico() {
    FILE *f = fopen("history.txt", "w");
    if (f != NULL) {
        fclose(f);
    }
}
