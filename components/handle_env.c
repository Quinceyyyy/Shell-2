/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** handle_env
*/

#include "../include/my.h"

static int del_elements(data_t *data)
{
    for (int b = 1; data->user_input[b] != NULL; b++) {
        my_unsetenv(data, data->user_input[b]);
    }
    if (data->command != NULL)
        my_unsetenv(data, data->user_input[1]);
    return 0;
}

int handle_env(data_t *data)
{
    if (my_strncmp(data->command, "env", my_strlen("env")) == 0)
        print_env(data);
    if (my_strncmp(data->command, "setenv", my_strlen("setenv")) == 0)
        my_setenv(data);
    if (my_strncmp(data->command, "unsetenv", my_strlen("unsetenv")) == 0)
        del_elements(data);
    return 0;
}
