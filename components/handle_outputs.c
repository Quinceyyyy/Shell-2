/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** handle_redirects
*/

#include "../include/my.h"

int output_labor(pid_t child, tree_t *tree, data_t *data)
{
    int fd = 0;
    char *file_name = tree->right->data;

    if (child == 0) {
        fd = open(file_name, O_CREAT | O_WRONLY | O_TRUNC, 0644);
        if (fd == -1) {
            perror("COUNDLNT OPEN FILE\n");
            exit(84);
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
        exec_trees(tree->left, data);
        exit(-1);
    } else {
        waitpid(child, &data->status, 0);
    }
    return 0;
}

int handle_output(tree_t *tree, data_t *data)
{
    int checker = 0;
    pid_t child = fork();

    if (child < 0) {
        perror("FORK IN HANDLE_OUTPUT FAILED\n");
        exit(84);
    }
    data->return_save = output_labor(child, tree, data);
    if (check_status(data) == 139) {
        data->return_save = 139;
        return 0;
    }
    return 0;
}
