/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell2-frederick.jeffcock
** File description:
** my_strdup_char
*/

#include "../include/my.h"

char *strdup_char(char c)
{
    char *data = malloc(sizeof(char) * 2);

    data[0] = c;
    data[1] = '\0';
    return data;
}
