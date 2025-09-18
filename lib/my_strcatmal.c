/*
** EPITECH PROJECT, 2025
** B-PSU-200-MPL-2-1-minishell1-frederick.jeffcock
** File description:
** my_strcatmal
*/

#include "../include/my.h"

char *my_strcat_mal(char *dest, char *const src)
{
    int i = 0;
    int j = 0;
    size_t length = (my_strlen(dest) + my_strlen(src)) + 1;
    char *pathpath = malloc(sizeof(char) * length);

    if (pathpath == NULL)
        exit(84);
    my_strcpy(pathpath, dest);
    while (pathpath[i] != '\0') {
        i++;
    }
    while (src[j] != '\0') {
        pathpath[i] = src[j];
        i++;
        j++;
    }
    pathpath[i] = '\0';
    return pathpath;
}
