/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_strlen
*/

#include "../include/my.h"

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return i;
}
