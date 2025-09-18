/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** run_solo_leaf
*/

#include "../include/my.h"

int leaf_labor(char **command, data_t *data, pid_t leaf_child)
{
    int status;

    if (leaf_child < 0) {
        perror("FORKED FAILED\n");
        exit(84);
    }
    if (leaf_child == 0) {
        execve(command[0], command, NULL);
        exit(1);
    } else {
        waitpid(leaf_child, &status, 0);
    }
    if (WIFEXITED(data->status))
        return WEXITSTATUS(data->status);
    return 0;
}

int run_solo_leaf(char **command, data_t *data)
{
    pid_t leaf_child = fork();

    leaf_labor(command, data, leaf_child);
    return 0;
}
