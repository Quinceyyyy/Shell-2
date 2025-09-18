/*
** EPITECH PROJECT, 2024
** Untitled (Workspace)
** File description:
** my_strdup
*/

#include "../include/my.h"

char *my_strdup(char const *src)
{
    int len = my_strlen(src) + 1;
    char *str = malloc(sizeof(char) * len);

    if (str == NULL)
        return NULL;
    my_strcpy(str, src);
    return str;
}
