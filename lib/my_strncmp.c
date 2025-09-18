/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_strncmp
*/

#include "../include/my.h"

int my_strncmp(char const *s1, char const *s2, int n)
{
    for (int i = 0; s1[i] != '\0' && (s2[i] != '\0' && i < n); i++) {
        if (s1[i] != s2[i]) {
            return (s1[i] - s2[i]);
        }
    }
    return 0;
}
