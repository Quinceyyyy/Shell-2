/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** env_error_checks
*/

#include "../include/my.h"

void is_clone_null(data_t *data)
{
    if (data->env_clone == NULL)
        exit(84);
}

int check_del_env_key(data_t *data)
{
    if (data->user_input[1] == NULL)
        return -1;
    return 0;
}

static int single_setenv(data_t *data)
{
    if (data->user_input[1] == NULL) {
        print_env(data);
        data->return_save = 1;
        return 1;
    }
    return 0;
}

static int check_key(data_t *data)
{
    int wrong_format = 0;

    if (data->user_input[1][0] != '_' && !
        (data->user_input[1][0] >= 'A' && data->user_input[1][0] <= 'Z' ||
    (data->user_input[1][0] >= 'a' && data->user_input[1][0] <= 'z'))) {
        my_putstr("setenv: Variable name must begin with a letter.\n");
        return 84;
    }
    for (int i = 0; data->user_input[1][i] != '\0'; i++) {
        if (!((data->user_input[1][i] >= 'A' &&
            data->user_input[1][i] <= 'Z') ||
        (data->user_input[1][i] >= 'a' && data->user_input[1][i] <= 'z') ||
        (data->user_input[1][i] >= '0' && data->user_input[1][i] <= '9') ||
        (data->user_input[1][i] == '_'))) {
            my_putstr("setenv: Variable name must "
            "contain alphanumeric characters.\n");
            return 84;
        }
    }
    return 0;
}

int handle_cases(data_t *data)
{
    int return_val = 0;

    return_val = single_setenv(data);
    if (return_val == 1)
        return 84;
    return_val = check_key(data);
    if (return_val == 84) {
        data->return_save = 1;
        return 84;
    }
    return 0;
}
