/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** free_mallocs
*/

#include "../include/my.h"

static void free_user_input(data_t *data)
{
    if (data->user_input != NULL) {
        for (int i = 0; data->user_input[i] != NULL; i++) {
            free(data->user_input[i]);
        }
        free(data->user_input);
        data->user_input = NULL;
    }
    return;
}

static void free_env(data_t *data)
{
    if (data->env_clone == NULL)
        return;
    if (data->HOME_backup != NULL) {
        free(data->HOME_backup);
        data->HOME_backup = NULL;
    }
    if (data->PATH_backup != NULL) {
        free(data->PATH_backup);
        data->PATH_backup = NULL;
    }
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        free(data->env_clone[i]);
    }
    free(data->env_clone);
}

static void more_frees(data_t *data, char *line)
{
    if (line != NULL) {
        free(line);
        line = NULL;
    }
    if (data->clone_malloc == true)
        free_env(data);
}

void exit_free_mallocs(data_t *data, char *line)
{
    if (data->command != NULL) {
        free(data->command);
        data->command = NULL;
    }
    free_user_input(data);
    if (data->PATH_var != NULL) {
        free(data->PATH_var);
        data->PATH_var = NULL;
    }
    if (data->current_pwd != NULL) {
        free(data->current_pwd);
        data->current_pwd = NULL;
    }
    if (data->new_oldpwd != NULL) {
        free(data->new_oldpwd);
        data->new_oldpwd = NULL;
    }
    more_frees(data, line);
    free(data);
}

int post_exec_free(data_t *data)
{
    if (data->command != NULL) {
        free(data->command);
        data->command = NULL;
    }
    if (data->cmnd_path != NULL) {
        free(data->cmnd_path);
        data->cmnd_path = NULL;
    }
    free_user_input(data);
    if (data->PATH_var != NULL) {
        free(data->PATH_var);
        data->PATH_var = NULL;
    }
    if (data->islegit == true)
        data->islegit = false;
    return 0;
}
