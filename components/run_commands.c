/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** run_commands
*/

#include "../include/my.h"

int run_path(data_t *data)
{
    if (access(data->command, X_OK) == 0) {
        return 0;
    }
    return -1;
}

static int child_labor(data_t *data, pid_t child)
{
    int checker = 0;

    if (child < 0) {
        perror("FORKED FAILED\n");
        exit(84);
    }
    if (child == 0) {
        checker = execve(data->cmnd_path, data->user_input, data->env_clone);
        if (checker == -1) {
            execve(data->command, data->user_input, data->env_clone);
        }
    } else {
        waitpid(child, &data->status, 0);
    }
    if (WIFEXITED(data->status))
        return WEXITSTATUS(data->status);
    return 0;
}

int run_commands(data_t *data)
{
    pid_t child = fork();

    data->return_save = child_labor(data, child);
    if (check_status(data) == 139) {
        data->return_save = 139;
        return 0;
    }
    return 0;
}
