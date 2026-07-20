#ifndef SYSTEM_UTILS_H
#define SYSTEM_UTILS_H

#include <stddef.h>

#ifdef _WIN32
#include <direct.h>
#include <process.h>
#define orbit_mkdir(path) _mkdir(path)
#else
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#define orbit_mkdir(path) mkdir(path, 0755)
#endif

void print_prompt(void);
void get_orbit_dir(char *path, size_t size);
int execute_external(char **args);

#endif
