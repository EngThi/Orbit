#include "system_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#define getcwd _getcwd
#endif

void get_orbit_dir(char *path, size_t size) {
    const char *home = getenv("HOME");
    if (home == NULL) {
#ifdef _WIN32
        home = getenv("USERPROFILE");
        if (home == NULL) {
            home = getenv("APPDATA");
        }
#endif
    }

    if (home == NULL) {
        snprintf(path, size, ".");
    } else {
        snprintf(path, size, "%s/.orbit", home);
    }
    orbit_mkdir(path);
}

void print_prompt(void) {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("[Orbit][%s] > ", cwd);
    } else {
        printf("[Orbit] > ");
    }
    fflush(stdout);
}

int execute_external(char **args) {
    if (args == NULL || args[0] == NULL) {
        return -1;
    }

#ifdef _WIN32
    intptr_t status = _spawnvp(_P_WAIT, args[0], (const char * const *)args);
    if (status == -1) {
        char cmd[512] = "";
        for (int i = 0; args[i] != NULL; i++) {
            strcat(cmd, args[i]);
            strcat(cmd, " ");
        }
        int res = system(cmd);
        if (res != 0) {
            fprintf(stderr, "Orbit: command not found: %s\n", args[0]);
        }
        return res;
    }
    return (int)status;
#else
    pid_t pid = fork();
    if (pid < 0) {
        perror("Orbit: fork failed");
        return -1;
    } else if (pid == 0) {
        execvp(args[0], args);
        fprintf(stderr, "Orbit: command not found: %s\n", args[0]);
        exit(127);
    } else {
        int status;
        waitpid(pid, &status, 0);
        return WEXITSTATUS(status);
    }
#endif
}
