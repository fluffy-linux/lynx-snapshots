/*
 * liblynx-shell.so: runs commands by the shell, for LYShellFunction()
 */
#include <stdio.h>
#include <stdlib.h>

int lynx_system(const char *command)
{
    return system(command);
}

FILE *lynx_popen(const char *command, const char *mode)
{
    return popen(command, mode);
}
