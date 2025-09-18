/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** env_mallocs_checks
*/

#include "../include/my.h"

void check_env_mallocs(char **new_env_copies)
{
    if (new_env_copies == NULL) {
        free(new_env_copies);
        exit(84);
    }
}
