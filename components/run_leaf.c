/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** run_leaf
*/

#include "../include/my.h"

int run_leaf_path(data_t *data)
{
    if (access(data->command, X_OK) == 0) {
        return 0;
    }
    return -1;
}

static int leaf_child_labor(char *command, char **child_cmd,
    pid_t tree_child, data_t *data)
{
    int checker = 0;

    if (tree_child < 0) {
        perror("FORKED FAILED\n");
        exit(84);
    }
    if (tree_child == 0) {
        checker = execve(command, child_cmd, data->env_clone);
        perror("execve");
        if (checker == -1) {
            execve(command, child_cmd, data->env_clone);
            perror("execve");
        }
    } else {
        waitpid(tree_child, &data->status, 0);
    }
    if (WIFEXITED(data->status))
        return WEXITSTATUS(data->status);
    return 0;
}

int run_leaf(char *command, char **child_cmd, data_t *data)
{
    pid_t tree_child = fork();

    leaf_child_labor(command, child_cmd, tree_child, data);
    if (check_status(data) == 139) {
        data->return_save = 139;
        return 0;
    }
    return 0;
}
