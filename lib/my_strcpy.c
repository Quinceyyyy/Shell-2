/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_strcpy
*/

#include "../include/my.h"

char *my_strcpy(char *dest, char const *src)
{
    int i = 0;

    for (; src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
    return dest;
}
