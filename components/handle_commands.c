/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** handle_commands
*/

#include "../include/my.h"

static void command_not_legit(data_t *data)
{
    my_putstr(data->command);
    my_putstr(": Command not found.\n");
    data->return_save = 1;
}

void check_validity(data_t *data, char *command_path)
{
    char *full_PATH = my_strdup(data->PATH_var);
    char *temp_cmnd = NULL;
    char *path_var = strtok(full_PATH, ":");

    for (; path_var != NULL;) {
        temp_cmnd = my_strcat_mal(path_var, "/");
        command_path = my_strcat_mal(temp_cmnd, data->command);
        free(temp_cmnd);
        if (access(command_path, F_OK) == 0) {
            data->cmnd_path = my_strdup(command_path);
            data->islegit = true;
            free(full_PATH);
            free(command_path);
            return;
        }
        free(command_path);
        path_var = strtok(NULL, ":");
    }
    free(full_PATH);
    return;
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

int handle_special_reqs(data_t *data)
{
    if (my_strncmp(data->command, "./", my_strlen("./")) == 0) {
        is_it_an_elf(data);
        return 0;
    }
    if (my_strncmp(data->command, "/", my_strlen("/")) == 0) {
        if (run_path(data) != 0) {
            data->return_save = 1;
            return 0;
        }
        run_commands(data);
        return 0;
    }
}

int handle_commands(data_t *data)
{
    char *command_path = NULL;

    if (handle_special_reqs(data) == 0)
        return 0;
    parse_path(data);
    check_validity(data, command_path);
    if (data->islegit == true) {
        run_commands(data);
    } else {
        command_not_legit(data);
    }
    return 0;
}
