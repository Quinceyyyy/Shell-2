/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_concat_strings
*/

#include "../include/my.h"

char *my_strcat(char *dest, char const *src)
{
    int i = 0;
    int j = 0;

    if (my_strlen(src) == 0)
        return dest;
    for (; dest[i] != '\0';) {
        i++;
    }
    for (; src[j] != '\0';) {
        dest[i] = src[j];
        i++;
        j++;
    }
    return dest;
}
