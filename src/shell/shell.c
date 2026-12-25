#include "shell/shell.h"
#include "utils/string.h"

static mck_shell_cmd g_cmds[MCK_MAX_SHELL_CMDS];
static mck_u32       g_cmd_count = 0;

void mck_shell_init(void) {
    mck_u32 i;
    g_cmd_count = 0;
    for (i = 0; i < MCK_MAX_SHELL_CMDS; ++i) {
        g_cmds[i].name = 0;
        g_cmds[i].help = 0;
        g_cmds[i].handler = 0;
    }
}

mck_result mck_shell_register(const char *name, const char *help, mck_shell_fn handler) {
    if (!name || !handler) {
        return MCK_INVALID_ARGUMENT;
    }
    if (g_cmd_count >= MCK_MAX_SHELL_CMDS) {
        return MCK_OUT_OF_SPACE;
    }
    g_cmds[g_cmd_count].name = name;
    g_cmds[g_cmd_count].help = help ? help : "";
    g_cmds[g_cmd_count].handler = handler;
    g_cmd_count++;
    return MCK_OK;
}

int mck_shell_exec(const char *name, int argc, const char **argv) {
    mck_u32 i;
    if (!name) return -1;
    for (i = 0; i < g_cmd_count; ++i) {
        if (mck_str_cmp(g_cmds[i].name, name) == 0 && g_cmds[i].handler) {
            return g_cmds[i].handler(argc, argv);
        }
    }
    return -1;
}
