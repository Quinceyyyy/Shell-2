/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** run_solo_leaf
*/

#include "../include/my.h"

static void command_not_legit(data_t *data)
{
    my_putstr(data->command);
    my_putstr(": Command not found.\n");
    data->return_save = 1;
}

char *check_leaf_validity(data_t *data, char *command_path, char *lineline)
{
    char *full_PATH = my_strdup(data->PATH_var);
    char *temp_cmnd = NULL;
    char *path_var = strtok(full_PATH, ":");

    for (; path_var != NULL;) {
        temp_cmnd = my_strcat_mal(path_var, "/");
        command_path = my_strcat_mal(temp_cmnd, lineline);
        free(temp_cmnd);
        if (access(command_path, F_OK) == 0) {
            data->islegit = true;
            free(full_PATH);
            return command_path;
        }
        free(command_path);
        path_var = strtok(NULL, ":");
    }
    free(full_PATH);
    return lineline;
}

static int parse_leaf_path(data_t *data)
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

int handle_leaf_commands(data_t *data, char *lineline)
{
    char *command_path = NULL;
    char *lineline_cmnd = NULL;
    char **line_arr = my_str_to_word_array(lineline, " \t\nNULL");

    parse_leaf_path(data);
    line_arr[0] = check_leaf_validity(data, command_path, line_arr[0]);
    if (data->islegit == true) {
        run_solo_leaf(line_arr, data);
    } else {
        command_not_legit(data);
    }
    return 0;
}
