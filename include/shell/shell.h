#ifndef MCK_SHELL_SHELL_H
#define MCK_SHELL_SHELL_H

#include "core.h"

#define MCK_MAX_SHELL_CMDS 32

typedef int (*mck_shell_fn)(int argc, const char **argv);

typedef struct mck_shell_cmd {
    const char  *name;
    const char  *help;
    mck_shell_fn handler;
} mck_shell_cmd;

/* Initializes the kernel shell command table. */
void       mck_shell_init(void);

/* Registers a shell command handler. */
mck_result mck_shell_register(const char *name, const char *help, mck_shell_fn handler);

/* Executes a registered command by name with the given arguments. */
int        mck_shell_exec(const char *name, int argc, const char **argv);

#endif
