/*
** EPITECH PROJECT, 2025
** binary_tree
** File description:
** str_to_word_array
*/

#include "../include/my.h"

static int count_words(char *str, char *delim)
{
    int count = 0;
    char *temp = my_strdup(str);
    char *token = strtok(temp, delim);

    while (token != NULL) {
        count++;
        token = strtok(NULL, delim);
    }
    free(temp);
    return count;
}

char **my_str_to_word_array(char *str, char *delim)
{
    int i = 0;
    int nbr_words = count_words(str, delim);
    char **array = malloc(sizeof(char *) * (nbr_words + 1));
    char *temp = my_strdup(str);
    char *token = strtok(temp, delim);

    for (; token != NULL; i++) {
        array[i] = my_strdup(token);
        token = strtok(NULL, delim);
    }
    array[i] = NULL;
    free(temp);
    return array;
}
