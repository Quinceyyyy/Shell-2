/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** exec_tree
*/

#include "../include/my.h"

static void tree_cmnd_not_legit(data_t *data)
{
    my_putstr(data->command);
    my_putstr(": Command not found.\n");
    data->return_save = 1;
}

static int parse_path(data_t *data)
{
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        if (my_strncmp(data->env_clone[i], "PATH=", my_strlen("PATH=")) == 0) {
            data->PATH_var = my_strdup((data->env_clone[i]
            + my_strlen("PATH=")));
            break;
        }
    }
    if (data->PATH_var == NULL)
        data->PATH_var = data->PATH_backup;
    return 0;
}

static int exect_parent(char **parent_cmnd, data_t *data, int *pipefd)
{
    char *parent_cdmnd_path = NULL;

    close(pipefd[1]);
    dup2(pipefd[0], STDIN_FILENO);
    parse_path(data);
    parent_cmnd[0] = check_leaf_validity(data, parent_cdmnd_path,
        parent_cmnd[0]);
    if (data->islegit == true) {
        run_leaf(parent_cmnd[0], parent_cmnd, data);
    } else {
        tree_cmnd_not_legit(data);
        exit(data->return_save);
    }
    return 0;
}

static int pre_run_leaf(data_t *data, char **child_cmnd, char *command_path)
{
    child_cmnd[0] = check_leaf_validity(data, command_path, child_cmnd[0]);
    if (data->islegit == true) {
        run_leaf(child_cmnd[0], child_cmnd, data);
    } else {
        tree_cmnd_not_legit(data);
    }
    return 0;
}

static int exect_child(char **child_cmnd, tree_t *tree,
    data_t *data, int *pipefd)
{
    char *command_path = NULL;

    close(pipefd[0]);
    dup2(pipefd[1], STDOUT_FILENO);
    parse_path(data);
    if (is_sep(child_cmnd[0], 0) == true) {
        exec_trees(tree, data);
    } else {
        pre_run_leaf(data, child_cmnd, command_path);
    }
    exit(0);
}

int exec_pipe(char **child_cmnd, char **parent_cmnd,
    tree_t *tree, data_t *data)
{
    int pipefd[2];
    pid_t new_child;

    pipe(pipefd);
    new_child = fork();
    if (new_child == 0) {
        exect_child(child_cmnd, tree, data, pipefd);
    } else {
        exect_parent(parent_cmnd, data, pipefd);
    }
}

int my_pipe(tree_t *tree, data_t *data)
{
    int status;
    char *temp = NULL;
    char **child_cmnd = NULL;
    char **parent_cmd = NULL;
    pid_t child = fork();

    child_cmnd = my_str_to_word_array(tree->left->data, "\t ");
    parent_cmd = my_str_to_word_array(tree->right->data, "\t ");
    if (child == 0) {
        exec_pipe(child_cmnd, parent_cmd, tree->left, data);
        exit(0);
    } else {
        waitpid(child, &status, 0);
    }
    return 0;
}

int exec_trees(tree_t *tree, data_t *data)
{
    int sep = which_sep(tree->data);
    char **cmd = NULL;

    if (sep != VOID) {
        if (sep == PIPE)
            my_pipe(tree, data);
        if (sep == OUTPUT)
            handle_output(tree, data);
    } else {
        cmd = my_str_to_word_array(tree->data, " \t");
        if (cmd == NULL)
            return 1;
        handle_leaf_commands(data, tree->data);
        free(cmd);
    }
    return 0;
}
