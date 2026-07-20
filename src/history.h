#ifndef HISTORY_H
#define HISTORY_H

#include <stddef.h>

void salvar_historico(const char *input);
void limpar_historico(void);
void get_history_filepath(char *path, size_t size);

#endif
