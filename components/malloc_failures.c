/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** malloc_failures
*/

#include "../include/my.h"

void checks_dups_cd(char *temps)
{
    if (temps == NULL) {
        my_putstr("MY_STRDUP FAILED\n");
        exit(84);
    }
}

int getline_fail(data_t *data, int tmp_return)
{
    perror("GETLINE FAILURE\n");
    exit(tmp_return);
}

void user_input_malloc_fail(data_t *data)
{
    if (data->user_input == NULL) {
        perror("DATA->USER_INPUT MALLOC FAILURE\n");
        free(data->user_input);
        free(data);
        exit(84);
    }
}
