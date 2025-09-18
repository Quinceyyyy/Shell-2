/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my_strdup_idx
*/

#include "../include/my.h"

char *my_strdup_idx(char *line, int start, int end)
{
    int new_len = (end - start) + 1;
    char *new_data = malloc(sizeof(char) * (new_len + 1));

    for (int p = 0; p < new_len; p++) {
        new_data[p] = line[start + p];
    }
    new_data[new_len] = '\0';
    return new_data;
}
