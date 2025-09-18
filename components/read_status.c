/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** read_status
*/

#include "../include/my.h"

int check_status(data_t *data)
{
    int signal_checker = 0;

    if (WIFSIGNALED(data->status)) {
        signal_checker = WTERMSIG(data->status);
        if (signal_checker == SIGSEGV) {
            my_putstr("Segmentation fault (core dumped)\n");
            return 139;
        }
    }
    return 0;
}
