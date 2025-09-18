/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** print_env
*/

#include "../include/my.h"


static void check_null(data_t *data)
{
    if (data->env_clone == NULL)
        exit(84);
}

void print_env(data_t *data)
{
    check_null(data);
    for (int i = 0; data->env_clone[i] != NULL; i++) {
        my_putstr(data->env_clone[i]);
        my_putchar('\n');
    }
    return;
}
